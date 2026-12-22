/*
 * snn_live_main.c  -  draw a shape, the spiking network in the FPGA says which one it was.
 *
 * PS: samples the IMU (through the PL, as in record_main.c), preprocesses in C (preprocess.h),
 *     writes the input to the SNN in the PL, reads the answer and prints it.
 * All three filters (raw, FIR, IIR) run on the same recording.
 *
 * Keys in the terminal (921600 baud):
 *   s  start / stop a recording (stops by itself after 5 s)
 *   f  which filter's answer the LEDs show (starts with FIR)
 *   d  also send the recording's raw samples (off at start), for checking against Python
 *   ?  status
 * LEDs: LD0..LD3 = circle, square, triangle, stroke, all four = idle. RGB red = recording.
 *
 * Output per recording:
 *   RESULT,seq=..,t_ms=..,model=SNN,filter=..,gesture=..,scores=a;b;c;d;e
 *   TIME,seq=..,filter=..,weights_us=..,prep_us=..,input_us=..,snn_us=..,read_us=..
 *   SPIKES,seq=..,filter=..,input=..,l1=..,l2=..,l3=..
 *
 * Next to this file: preprocess.h snn_dims.h snn_weights_raw.h snn_weights_fir.h snn_weights_iir.h
 */
#include <stdio.h>
#include <string.h>
#include "platform.h"
#include "xparameters.h"
#include "xil_io.h"
#include "xil_types.h"
#include "xuartps_hw.h"
#include "xsnn_top.h"

#include "snn_dims.h"
#include "snn_weights_raw.h"
#include "snn_weights_fir.h"
#include "snn_weights_iir.h"
#include "preprocess.h"

#define BRAM_BASE     0x40000000U
#define GPIO_BASE     0x41200000U
#define GPIO1_TRI     0x04U
#define GPIO2_DATA    0x08U
#define GPIO2_TRI     0x0CU
#define SNN_BASE      XPAR_XSNN_TOP_0_BASEADDR
#define UART_BASE     XPAR_XUARTPS_0_BASEADDR

/* ---- A9 global timer (counts at CPU clock / 2) ---- */
#define GT_BASE       0xF8F00200U
#define GT_HZ         325000000ULL

/* ---- sampling ---- */
#define SAMPLE_HZ     104U
#define MIN_SAMPLES   52U               /* 0.5 s */
#define TIMEOUT_US    20000U            /* longest wait for the FPGA to deliver one sample */

/* ---- BRAM words (Assignment 1 layout) ---- */
#define BRAM_WORD(n)  (BRAM_BASE + 4U * (n))
#define W_CMD 0
#define CMD_REQUEST   0x7U              /* accel + gyro + request */

#define N_CLASSES 5
static const char *class_name[N_CLASSES]  = { "idle", "circle", "square", "triangle", "stroke" };
static const u32   class_leds[N_CLASSES]  = { 0x0F, 0x01, 0x02, 0x04, 0x08 };
static const char *filter_name[PP_NFILT]  = { "raw", "FIR", "IIR" };
#define LED_REC 0x10U

static XSnn_top snn;
static int16_t  samples[PP_MAX_N][PP_CH];
static uint32_t sample_t_us[PP_MAX_N];
static int8_t   input[PP_CH * PP_T] __attribute__((aligned(4)));
static u32      words[S_C3 * S_C2 * S_KSIZE / 2];

static int      led_filter = PP_FIR, send_samples = 0;
static unsigned seq = 0;

/* ---------------------------------------------------------------- timer */
static void gt_enable(void) { Xil_Out32(GT_BASE + 0x08U, Xil_In32(GT_BASE + 0x08U) | 1U); }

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

/* ---------------------------------------------------------------- SNN */
#define SEND(name, src, bytes)                                              \
    do {                                                                    \
        memcpy(words, (src), (bytes));                                      \
        if (XSnn_top_Write_##name##_Words(&snn, 0, words, (bytes) / 4) != (bytes) / 4) \
            printf("write of " #name " failed\r\n");                        \
    } while (0)

/* biases are 32 bits in the SNN, one per word */
#define SEND_BIAS(name, src, count)                                         \
    do {                                                                    \
        for (int i_ = 0; i_ < (count); i_++)                                \
            words[i_] = (u32)(s32)(src)[i_];                                \
        if (XSnn_top_Write_##name##_Words(&snn, 0, words, (count)) != (count)) \
            printf("write of " #name " failed\r\n");                        \
    } while (0)

#define LOAD(F)                                                             \
    do {                                                                    \
        SEND(w1, SW1_##F, sizeof SW1_##F);  SEND_BIAS(b1, SB1_##F, S_C1);   \
        SEND(w2, SW2_##F, sizeof SW2_##F);  SEND_BIAS(b2, SB2_##F, S_C2);   \
        SEND(w3, SW3_##F, sizeof SW3_##F);  SEND_BIAS(b3, SB3_##F, S_C3);   \
        SEND(wfc, SWFC_##F, sizeof SWFC_##F);  SEND_BIAS(bfc, SBFC_##F, S_N_CLASS); \
        XSnn_top_Set_shift1(&snn, S_SHIFT1_##F);  XSnn_top_Set_th1(&snn, S_TH1_##F); \
        XSnn_top_Set_shift2(&snn, S_SHIFT2_##F);  XSnn_top_Set_th2(&snn, S_TH2_##F); \
        XSnn_top_Set_shift3(&snn, S_SHIFT3_##F);  XSnn_top_Set_th3(&snn, S_TH3_##F); \
    } while (0)

static void load_weights(int filter)
{
    if (filter == PP_RAW)      LOAD(raw);
    else if (filter == PP_FIR) LOAD(fir);
    else                       LOAD(iir);
}

/* preprocessing + SNN for one filter; returns the class, or -1 if the SNN does not answer */
static int classify(int n, int filter, u32 t_ms)
{
    u64 t = gt_now();
    load_weights(filter);
    u32 weights_us = us_since(t);

    t = gt_now();
    preprocess((const int16_t (*)[PP_CH])samples, n, filter, input);
    u32 prep_us = us_since(t);

    t = gt_now();
    SEND(x, input, sizeof input);
    u32 input_us = us_since(t);

    t = gt_now();
    XSnn_top_Start(&snn);
    while (!XSnn_top_IsDone(&snn)) {
        if (us_since(t) > 100000U) {
            printf("the SNN never finished\r\n");
            return -1;
        }
    }
    u32 snn_us = us_since(t);

    t = gt_now();
    u32 scores[S_N_CLASS];
    XSnn_top_Read_scores_Words(&snn, 0, scores, S_N_CLASS);
    int pred = (int)XSnn_top_Get_pred_r(&snn);
    u32 read_us = us_since(t);

    u32 spikes[4];
    XSnn_top_Read_spikes_Words(&snn, 0, spikes, 4);

    printf("RESULT,seq=%u,t_ms=%u,model=SNN,filter=%s,gesture=%s,scores=",
           seq, (unsigned)t_ms, filter_name[filter], class_name[pred]);
    for (int c = 0; c < S_N_CLASS; c++)
        printf("%d%s", (int)scores[c], c < S_N_CLASS - 1 ? ";" : "\r\n");
    printf("TIME,seq=%u,filter=%s,weights_us=%u,prep_us=%u,input_us=%u,snn_us=%u,read_us=%u\r\n",
           seq, filter_name[filter], (unsigned)weights_us, (unsigned)prep_us, (unsigned)input_us,
           (unsigned)snn_us, (unsigned)read_us);
    printf("SPIKES,seq=%u,filter=%s,input=%u,l1=%u,l2=%u,l3=%u\r\n", seq, filter_name[filter],
           (unsigned)spikes[0], (unsigned)spikes[1], (unsigned)spikes[2], (unsigned)spikes[3]);
    return pred;
}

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

    int answer[PP_NFILT];
    for (int f = 0; f < PP_NFILT; f++) {
        answer[f] = classify((int)n, f, t_ms);
        if (answer[f] < 0)
            return;
    }
    Xil_Out32(GPIO_BASE + GPIO2_DATA, class_leds[answer[led_filter]]);
    printf(">>> #%u  raw: %s   FIR: %s   IIR: %s   (%u samples)\r\n\r\n", seq,
           class_name[answer[PP_RAW]], class_name[answer[PP_FIR]], class_name[answer[PP_IIR]], (unsigned)n);
}

/* ---------------------------------------------------------------- main */
static void print_status(void)
{
    printf("INFO,fw=snn_live,sample_hz=%u,led_filter=%s,send_samples=%d\r\n",
           (unsigned)SAMPLE_HZ, filter_name[led_filter], send_samples);
    printf("keys: s = start/stop, f = LED filter, d = send samples\r\n");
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

    if (XSnn_top_Initialize(&snn, SNN_BASE) != XST_SUCCESS) {
        printf("SNN not found\r\n");
        return 1;
    }
    printf("\r\nGesture recognition on the FPGA (spiking network)\r\n");
    print_status();

    while (1) {
        int c = uart_get();
        if (c == 's') {
            do_recording(boot);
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
