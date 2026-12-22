/*
 * dfx_live_main.c  -  draw a shape, the FPGA says which one it was; the CNN and the SNN share ONE reconfigurable
 * region and are swapped at run time (DFX).
 *
 * Same sampling, preprocessing and message format as cnn_live_main.c / snn_live_main.c (see results/uart_pc/protocol.md),
 * so python/board_view.py shows it. Keys (921600 baud):
 *   s  start / stop a recording      n  swap the network (CNN <-> SNN, about 35 ms)
 *   f  LED filter                    d  send the recording's samples      ?  status
 * Extra line after a swap:  SWAP,to=<CNN|SNN>,total_us=..,stop_us=..,decouple_us=..,pcap_us=..,restart_us=..
 * Start-up: the CNN is loaded first.
 * Next to this file: preprocess.h, cnn_dims.h weights_*.h, snn_dims.h snn_weights_*.h, xcnn_top.c/.h/_hw.h, cnn_bin.h, snn_bin.h
 */
#include <stdio.h>
#include <string.h>
#include "platform.h"
#include "xparameters.h"
#include "xil_io.h"
#include "xil_types.h"
#include "xil_cache.h"
#include "xstatus.h"
#include "xgpio.h"
#include "xdevcfg.h"
#include "xdevcfg_hw.h"
#include "xuartps_hw.h"
#include "xsnn_top.h"
#include "xcnn_top.h"

#include "cnn_dims.h"
#include "weights_raw.h"
#include "weights_fir.h"
#include "weights_iir.h"
#include "snn_dims.h"
#include "snn_weights_raw.h"
#include "snn_weights_fir.h"
#include "snn_weights_iir.h"
#include "preprocess.h"
#include "snn_bin.h"
#include "cnn_bin.h"

#define NN_BASE     0x40010000U            /* both networks sit at this address, one at a time */
#define UART_BASE   XPAR_XUARTPS_0_BASEADDR
#define DFX_GPIO    XPAR_XGPIO_1_BASEADDR  /* axi_gpio_dfx */
#define PCAP_BASE   XPAR_XDEVCFG_0_BASEADDR

#define G_SHUTDOWN  0x1U
#define G_DECOUPLE  0x2U
#define G_RESET_N   0x4U
#define G_IN_SHUT   0x1U
#define G_DEC_STAT  0x2U


/* ---- A9 global timer (counts at CPU clock / 2) ---- */
#define GT_BASE     0xF8F00200U
#define GT_HZ       325000000ULL
static void gt_enable(void) { Xil_Out32(GT_BASE + 0x08U, Xil_In32(GT_BASE + 0x08U) | 1U); }
static u32  gt_low(void)    { return Xil_In32(GT_BASE); }
static u32  us_of(u32 ticks) { return (u32)(((u64)ticks * 1000000ULL) / GT_HZ); }
static void wait_us(u32 us)  { u32 t = gt_low(); while (us_of(gt_low() - t) < us) { } }

static XGpio gpio;
static XDcfg dcfg;
static XSnn_top snn;
static XCnn_top cnn;
static u32 gpio_out = G_RESET_N;           /* what channel 1 currently holds */

static void gpio_set(u32 mask, int on)
{
    gpio_out = on ? (gpio_out | mask) : (gpio_out & ~mask);
    XGpio_DiscreteWrite(&gpio, 1, gpio_out);
}

static int gpio_wait(u32 mask, u32 want, u32 timeout_us)
{
    u32 t = gt_low();
    while (((XGpio_DiscreteRead(&gpio, 2) & mask) != 0U) != (want != 0U))
        if (us_of(gt_low() - t) > timeout_us)
            return 0;
    return 1;
}

/* ---------------------------------------------------------------- PCAP */
static int pcap_init(void)
{
    XDcfg_Config *cfg = XDcfg_LookupConfig(PCAP_BASE);
    if (cfg == NULL || XDcfg_CfgInitialize(&dcfg, cfg, cfg->BaseAddr) != XST_SUCCESS)
        return 0;
    XDcfg_EnablePCAP(&dcfg);
    XDcfg_SelectPcapInterface(&dcfg);
    return 1;
}

#define PCAP_DONE   (XDCFG_IXR_DMA_DONE_MASK | XDCFG_IXR_D_P_DONE_MASK)

static int pcap_load(const unsigned char *bin, u32 bytes)
{
    Xil_DCacheFlushRange((INTPTR)bin, bytes);
    if (XDcfg_IsDmaBusy(&dcfg) == XST_SUCCESS)
        return 0;
    XDcfg_EnablePCAP(&dcfg);
    XDcfg_SelectPcapInterface(&dcfg);
    XDcfg_IntrClear(&dcfg, PCAP_DONE | XDCFG_IXR_ERROR_FLAGS_MASK);

    if (XDcfg_Transfer(&dcfg, (void *)((UINTPTR)bin | 1U), bytes / 4,
                       (void *)(UINTPTR)XDCFG_DMA_INVALID_ADDRESS, 0, XDCFG_NON_SECURE_PCAP_WRITE) != XST_SUCCESS)
        return 0;

    u32 t = gt_low(), st;
    for (;;) {
        st = XDcfg_IntrGetStatus(&dcfg);
        if (st & XDCFG_IXR_ERROR_FLAGS_MASK) { printf("PCAP error 0x%08x\r\n", (unsigned)st); return 0; }
        if ((st & PCAP_DONE) == PCAP_DONE) return 1;
        if (us_of(gt_low() - t) > 2000000U) { printf("PCAP timeout\r\n"); return 0; }
    }
}

/* ---------------------------------------------------------------- swap */
typedef struct { u32 stop, decouple, pcap, restart, total; } swap_t;

static int swap_to(const unsigned char *bin, u32 bytes, swap_t *s)
{
    u32 t0 = gt_low();

    gpio_set(G_RESET_N, 0);                          /* 1. reset and shutdown request */
    gpio_set(G_SHUTDOWN, 1);
    if (!gpio_wait(G_IN_SHUT, 1, 100000U)) { printf("no in_shutdown\r\n"); return 0; }
    u32 t1 = gt_low();

    gpio_set(G_DECOUPLE, 1);                         /* 2. decouple */
    if (!gpio_wait(G_DEC_STAT, 1, 100000U)) { printf("no decouple_status\r\n"); return 0; }
    u32 t2 = gt_low();

    if (!pcap_load(bin, bytes)) return 0;            /* 3. new logic */
    u32 t3 = gt_low();

    gpio_set(G_DECOUPLE, 0);                         /* 4. back to the fixed logic */
    gpio_wait(G_DEC_STAT, 0, 100000U);
    gpio_set(G_SHUTDOWN, 0);
    gpio_wait(G_IN_SHUT, 0, 100000U);
    wait_us(10);
    gpio_set(G_RESET_N, 1);
    wait_us(10);
    u32 t4 = gt_low();

    s->stop = us_of(t1 - t0);
    s->decouple = us_of(t2 - t1);
    s->pcap = us_of(t3 - t2);
    s->restart = us_of(t4 - t3);
    s->total = us_of(t4 - t0);
    return 1;
}


#define BRAM_BASE     0x40000000U
#define GPIO_BASE     0x41200000U
#define GPIO1_TRI     0x04U
#define GPIO2_DATA    0x08U
#define GPIO2_TRI     0x0CU

/* ---- sampling ---- */
#define SAMPLE_HZ     104U
#define MIN_SAMPLES   52U               /* 0.5 s */
#define TIMEOUT_US    20000U            /* longest wait for the FPGA to deliver one sample */

#define BRAM_WORD(n)  (BRAM_BASE + 4U * (n))
#define W_CMD 0
#define CMD_REQUEST   0x7U              /* accel + gyro + request */

#define N_CLASSES 5
static const char *class_name[N_CLASSES]  = { "idle", "circle", "square", "triangle", "stroke" };
static const u32   class_leds[N_CLASSES]  = { 0x0F, 0x01, 0x02, 0x04, 0x08 };
static const char *filter_name[PP_NFILT]  = { "raw", "FIR", "IIR" };
#define LED_REC 0x10U

static int16_t  samples[PP_MAX_N][PP_CH];
static uint32_t sample_t_us[PP_MAX_N];
static int8_t   input[PP_CH * PP_T] __attribute__((aligned(4)));
static u32      words[S_C3 * S_C2 * S_KSIZE / 2];

static XSnn_top snn;
static XCnn_top cnn;
static int      net_is_snn = 0;
static int      led_filter = PP_FIR, send_samples = 0;
static unsigned seq = 0;

static u64 gt_now(void)
{
    u32 hi, lo, hi2;
    do {
        hi  = Xil_In32(GT_BASE + 4U);
        lo  = Xil_In32(GT_BASE + 0U);
        hi2 = Xil_In32(GT_BASE + 4U);
    } while (hi != hi2);
    return ((u64)hi << 32) | lo;
}
static u32 us_since(u64 t0) { return (u32)(((gt_now() - t0) * 1000000ULL) / GT_HZ); }

/* ---------------------------------------------------------------- IMU sample */
static int read_sample(int16_t out[PP_CH])
{
    u64 start = gt_now();
    Xil_Out32(BRAM_WORD(W_CMD), CMD_REQUEST);
    while (Xil_In32(BRAM_WORD(W_CMD)) != 0U) {          /* the FPGA clears word 0 when ready */
        if (us_since(start) > TIMEOUT_US) {
            Xil_Out32(BRAM_WORD(W_CMD), 0);
            return 0;
        }
    }
    for (int i = 0; i < PP_CH; i++)
        out[i] = (int16_t)Xil_In32(BRAM_WORD(1 + i));
    return 1;
}

static int uart_get(void)
{
    if (XUartPs_IsReceiveData(UART_BASE))
        return (int)XUartPs_ReadReg(UART_BASE, XUARTPS_FIFO_OFFSET) & 0xFF;
    return -1;
}


/* ---------------------------------------------------------------- weights */
#define CSEND(name, src, bytes)                                             \
    do { memcpy(words, (src), (bytes));                                     \
         if (XCnn_top_Write_##name##_Words(&cnn, 0, words, (bytes) / 4) != (bytes) / 4) \
             printf("write of " #name " failed\r\n"); } while (0)
#define CLOAD(F)                                                            \
    do {                                                                    \
        CSEND(w1, W1_##F, sizeof W1_##F);  CSEND(b1, B1_##F, sizeof B1_##F);  \
        CSEND(w2, W2_##F, sizeof W2_##F);  CSEND(b2, B2_##F, sizeof B2_##F);  \
        CSEND(w3, W3_##F, sizeof W3_##F);  CSEND(b3, B3_##F, sizeof B3_##F);  \
        CSEND(wfc, WFC_##F, sizeof WFC_##F);  CSEND(bfc, BFC_##F, sizeof BFC_##F); \
        XCnn_top_Set_shift1(&cnn, SHIFT1_##F);                              \
        XCnn_top_Set_shift2(&cnn, SHIFT2_##F);                              \
        XCnn_top_Set_shift3(&cnn, SHIFT3_##F);                              \
    } while (0)

#define SSEND(name, src, bytes)                                             \
    do { memcpy(words, (src), (bytes));                                     \
         if (XSnn_top_Write_##name##_Words(&snn, 0, words, (bytes) / 4) != (bytes) / 4) \
             printf("write of " #name " failed\r\n"); } while (0)
#define SSEND_BIAS(name, src, count)                                        \
    do { for (int i_ = 0; i_ < (count); i_++) words[i_] = (u32)(s32)(src)[i_]; \
         if (XSnn_top_Write_##name##_Words(&snn, 0, words, (count)) != (count)) \
             printf("write of " #name " failed\r\n"); } while (0)
#define SLOAD(F)                                                            \
    do {                                                                    \
        SSEND(w1, SW1_##F, sizeof SW1_##F);  SSEND_BIAS(b1, SB1_##F, S_C1);   \
        SSEND(w2, SW2_##F, sizeof SW2_##F);  SSEND_BIAS(b2, SB2_##F, S_C2);   \
        SSEND(w3, SW3_##F, sizeof SW3_##F);  SSEND_BIAS(b3, SB3_##F, S_C3);   \
        SSEND(wfc, SWFC_##F, sizeof SWFC_##F);  SSEND_BIAS(bfc, SBFC_##F, S_N_CLASS); \
        XSnn_top_Set_shift1(&snn, S_SHIFT1_##F);  XSnn_top_Set_th1(&snn, S_TH1_##F); \
        XSnn_top_Set_shift2(&snn, S_SHIFT2_##F);  XSnn_top_Set_th2(&snn, S_TH2_##F); \
        XSnn_top_Set_shift3(&snn, S_SHIFT3_##F);  XSnn_top_Set_th3(&snn, S_TH3_##F); \
    } while (0)

static void load_weights(int filter)
{
    if (net_is_snn) {
        if (filter == PP_RAW) SLOAD(raw); else if (filter == PP_FIR) SLOAD(fir); else SLOAD(iir);
    } else {
        if (filter == PP_RAW) CLOAD(raw); else if (filter == PP_FIR) CLOAD(fir); else CLOAD(iir);
    }
}

static void read_scores(long long out[N_CLASS])
{
    u32 w[2 * N_CLASS];
    XCnn_top_Read_scores_Words(&cnn, 0, w, 2 * N_CLASS);
    for (int c = 0; c < N_CLASS; c++) {
        u64 v = ((u64)(w[2 * c + 1] & 0xFFFFU) << 32) | w[2 * c];
        out[c] = (long long)(v << 16) >> 16;            /* 48 bit -> 64 bit, keep the sign */
    }
}

static void print_ll(long long v)
{
    char s[24];
    int n = 0;
    u64 u = (v < 0) ? (u64)(-v) : (u64)v;
    do { s[n++] = (char)('0' + u % 10); u /= 10; } while (u);
    if (v < 0) s[n++] = '-';
    while (n) putchar(s[--n]);
}

/* preprocessing + the network that is in the region for one filter; returns the class, or -1 */
static int classify(int n, int filter, u32 t_ms)
{
    u64 t = gt_now();
    load_weights(filter);
    u32 weights_us = us_since(t);

    t = gt_now();
    preprocess((const int16_t (*)[PP_CH])samples, n, filter, input);
    u32 prep_us = us_since(t);

    t = gt_now();
    memcpy(words, input, sizeof input);
    if (net_is_snn) XSnn_top_Write_x_Words(&snn, 0, words, sizeof input / 4);
    else            XCnn_top_Write_x_Words(&cnn, 0, words, sizeof input / 4);
    u32 input_us = us_since(t);

    t = gt_now();
    if (net_is_snn) XSnn_top_Start(&snn); else XCnn_top_Start(&cnn);
    while (!(net_is_snn ? XSnn_top_IsDone(&snn) : XCnn_top_IsDone(&cnn))) {
        if (us_since(t) > 100000U) {
            printf("the %s never finished\r\n", net_is_snn ? "SNN" : "CNN");
            return -1;
        }
    }
    u32 net_us = us_since(t);

    t = gt_now();
    long long scores[N_CLASS];
    int pred;
    u32 spikes[4] = {0, 0, 0, 0};
    if (net_is_snn) {
        u32 sc[N_CLASS];
        XSnn_top_Read_scores_Words(&snn, 0, sc, N_CLASS);
        for (int c = 0; c < N_CLASS; c++) scores[c] = (s32)sc[c];
        pred = (int)XSnn_top_Get_pred_r(&snn);
    } else {
        read_scores(scores);
        pred = (int)XCnn_top_Get_pred_r(&cnn);
    }
    u32 read_us = us_since(t);
    if (net_is_snn) XSnn_top_Read_spikes_Words(&snn, 0, spikes, 4);

    printf("RESULT,seq=%u,t_ms=%u,model=%s,filter=%s,gesture=%s,scores=", seq, (unsigned)t_ms,
           net_is_snn ? "SNN" : "CNN", filter_name[filter], class_name[pred]);
    for (int c = 0; c < N_CLASS; c++) {
        print_ll(scores[c]);
        putchar(c < N_CLASS - 1 ? ';' : '\r');
    }
    printf("\nTIME,seq=%u,filter=%s,weights_us=%u,prep_us=%u,input_us=%u,%s=%u,read_us=%u\r\n",
           seq, filter_name[filter], (unsigned)weights_us, (unsigned)prep_us, (unsigned)input_us,
           net_is_snn ? "snn_us" : "cnn_us", (unsigned)net_us, (unsigned)read_us);
    if (net_is_snn)
        printf("SPIKES,seq=%u,filter=%s,input=%u,l1=%u,l2=%u,l3=%u\r\n", seq, filter_name[filter],
               (unsigned)spikes[0], (unsigned)spikes[1], (unsigned)spikes[2], (unsigned)spikes[3]);
    return pred;
}

static int do_swap(int to_snn);
static int auto_swap = 1;       /* after every drawing: first network answers, swap, other network answers on the same drawing, swap back; key a toggles */

/* ---------------------------------------------------------------- one recording */
static void do_recording(u64 boot)
{
    u32 n = 0, timeouts = 0;
    const u64 period = GT_HZ / SAMPLE_HZ;

    Xil_Out32(GPIO_BASE + GPIO2_DATA, LED_REC);
    printf("REC_START,0,live\r\n");

    u64 t0 = gt_now();
    while (us_since(t0) < 4000U) { }                    /* let that line leave the UART */
    t0 = gt_now();
    u64 next = t0;

    while (n < PP_MAX_N) {
        if (uart_get() == 's')
            break;
        if (gt_now() >= next) {
            u32 t_us = us_since(t0);
            next += period;
            if (read_sample(samples[n])) {
                sample_t_us[n] = t_us;
                n++;
            } else {
                timeouts++;
            }
        }
    }

    u32 dur_us = us_since(t0);
    u32 t_ms = (u32)(((gt_now() - boot) * 1000ULL) / GT_HZ);
    Xil_Out32(GPIO_BASE + GPIO2_DATA, 0);
    printf("REC_STOP,%u\r\n", (unsigned)n);
    if (n < MIN_SAMPLES) {
        printf("REC_DISCARD,%u (too short)\r\n", (unsigned)n);
        return;
    }

    seq++;
    if (send_samples) {
        printf("REC_BEGIN,0,live,%u\r\n", (unsigned)n);
        for (u32 i = 0; i < n; i++)
            printf("D,%u,%u,%d,%d,%d,%d,%d,%d\r\n", (unsigned)i, (unsigned)sample_t_us[i],
                   samples[i][0], samples[i][1], samples[i][2], samples[i][3], samples[i][4], samples[i][5]);
        printf("REC_END,%u,%u,%u\r\n", (unsigned)n, (unsigned)dur_us, (unsigned)timeouts);
    } else if (timeouts) {
        printf("warning: %u samples missed\r\n", (unsigned)timeouts);
    }

    /* the network in the region answers with all three filters, then the region is swapped, the other network
       answers on the same recording, and the region is swapped back */
    int first_is_snn = net_is_snn;
    int answer[PP_NFILT], answer2[PP_NFILT] = {0, 0, 0};
    for (int f = 0; f < PP_NFILT; f++) {
        answer[f] = classify((int)n, f, t_ms);
        if (answer[f] < 0)
            return;
    }
    Xil_Out32(GPIO_BASE + GPIO2_DATA, class_leds[answer[led_filter]]);
    if (auto_swap && do_swap(!first_is_snn)) {
        int ok2 = 1;
        for (int f = 0; f < PP_NFILT; f++) {
            answer2[f] = classify((int)n, f, t_ms);
            if (answer2[f] < 0) { ok2 = 0; break; }
        }
        do_swap(first_is_snn);                       /* back to the first network for the next drawing */
        if (ok2) {
            printf(">>> #%u  %s  raw: %s   FIR: %s   IIR: %s   |   %s  raw: %s   FIR: %s   IIR: %s   (%u samples)\r\n\r\n", seq,
                   first_is_snn ? "SNN" : "CNN", class_name[answer[PP_RAW]], class_name[answer[PP_FIR]], class_name[answer[PP_IIR]],
                   first_is_snn ? "CNN" : "SNN", class_name[answer2[PP_RAW]], class_name[answer2[PP_FIR]], class_name[answer2[PP_IIR]],
                   (unsigned)n);
            return;
        }
    }
    printf(">>> #%u  raw: %s   FIR: %s   IIR: %s   (%u samples)\r\n\r\n", seq,
           class_name[answer[PP_RAW]], class_name[answer[PP_FIR]], class_name[answer[PP_IIR]], (unsigned)n);
}

/* ---------------------------------------------------------------- swap */
static int do_swap(int to_snn)
{
    swap_t s;
    u64 t0 = gt_now();
    if (!swap_to(to_snn ? snn_bin : cnn_bin, to_snn ? SNN_BIN_SIZE : CNN_BIN_SIZE, &s)) {
        printf("SWAP,to=%s,failed\r\n", to_snn ? "SNN" : "CNN");
        return 0;
    }
    net_is_snn = to_snn;
    printf("SWAP,to=%s,total_us=%u,stop_us=%u,decouple_us=%u,pcap_us=%u,restart_us=%u,wall_us=%u\r\n",
           to_snn ? "SNN" : "CNN", (unsigned)s.total, (unsigned)s.stop, (unsigned)s.decouple, (unsigned)s.pcap,
           (unsigned)s.restart, (unsigned)us_since(t0));
    return 1;
}

static void print_status(void)
{
    printf("INFO,fw=dfx_live,net=%s,auto_swap=%d,sample_hz=%u,led_filter=%s,send_samples=%d\r\n", net_is_snn ? "SNN" : "CNN",
           auto_swap, (unsigned)SAMPLE_HZ, filter_name[led_filter], send_samples);
    printf("keys: s = start/stop, a = auto swap on/off, n = swap by hand, f = LED filter, d = send samples\r\n");
}

int main(void)
{
    init_platform();
    gt_enable();
    u64 boot = gt_now();

    Xil_Out32(GPIO_BASE + GPIO1_TRI, 0x3U);
    Xil_Out32(GPIO_BASE + GPIO2_TRI, 0x0U);
    Xil_Out32(GPIO_BASE + GPIO2_DATA, 0);
    Xil_Out32(BRAM_WORD(W_CMD), 0);

    if (XGpio_Initialize(&gpio, DFX_GPIO) != XST_SUCCESS) { printf("DFX GPIO not found\r\n"); return 1; }
    XGpio_SetDataDirection(&gpio, 1, 0x0U);
    XGpio_SetDataDirection(&gpio, 2, 0x3U);
    XGpio_DiscreteWrite(&gpio, 1, gpio_out);
    if (!pcap_init()) { printf("PCAP not found\r\n"); return 1; }
    XSnn_top_Config scfg = {0};  scfg.Control_BaseAddress = NN_BASE;
    XCnn_top_Config ccfg = {0};  ccfg.Control_BaseAddress = NN_BASE;
    XSnn_top_CfgInitialize(&snn, &scfg);
    XCnn_top_CfgInitialize(&cnn, &ccfg);

    printf("\r\nGesture recognition on the FPGA, CNN and SNN swapped at run time\r\n");
    if (!do_swap(0)) return 1;                        /* start with the CNN */
    print_status();

    while (1) {
        int c = uart_get();
        if (c == 's') {
            do_recording(boot);
        } else if (c == 'n') {
            do_swap(!net_is_snn);
            print_status();
        } else if (c == 'a') {
            auto_swap = !auto_swap;
            print_status();
        } else if (c == 'f') {
            led_filter = (led_filter + 1) % PP_NFILT;
            print_status();
        } else if (c == 'd') {
            send_samples = !send_samples;
            print_status();
        } else if (c == '?') {
            print_status();
        }
    }
}
