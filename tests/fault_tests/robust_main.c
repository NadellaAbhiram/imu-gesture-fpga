/*
 * robust_main.c (built from dfx_main.c)  -  robustness tests of the accelerators; swaps the CNN and the SNN in the FPGA while the program runs (DFX).
 *
 * The CNN and the SNN share one reconfigurable region (rp_nn). The ARM loads a partial bitstream through
 * the PCAP to change which network sits there. The fixed part (UART, GPIO, interconnect) keeps running.
 *
 * Swap sequence (axi_gpio_dfx at 0x41210000):
 *   channel 1 (outputs): bit0 = shutdown request, bit1 = decouple, bit2 = reset_n of the region (0 = held in reset)
 *   channel 2 (inputs) : bit0 = in_shutdown,      bit1 = decouple_status
 *   1. hold the region in reset and ask the DFX AXI Shutdown Manager to stop traffic; wait for in_shutdown
 *   2. decouple the region (its outputs are cut off from the fixed logic)
 *   3. send the partial bitstream through the PCAP
 *   4. remove the decoupling, release the shutdown, release the reset
 *   5. load the weights again (the new network starts empty)
 *
 * Test: SNN -> CNN -> SNN -> CNN, each time with the same 50 live drawings (IIR filter). Every score is compared
 * with the Python integer reference, and a confusion matrix is printed for each network.
 *
 * Files next to this one: cnn_dims.h weights_iir.h tv_iir.h snn_dims.h snn_weights_iir.h snn_tv_iir.h
 *   xcnn_top.c xcnn_top.h xcnn_top_hw.h (CNN driver, copied from the HLS export) snn_bin.h cnn_bin.h
 * The SNN driver comes from the platform. Terminal: 921600 baud.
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
#include "weights_iir.h"
#include "tv_iir.h"
#include "snn_dims.h"
#include "snn_weights_iir.h"
#include "snn_tv_iir.h"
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

#define N_TESTS     50
#define X_BYTES     (C0 * L0)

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

/* ---------------------------------------------------------------- weights */
static u32 words[S_C3 * S_C2 * S_KSIZE / 2];

#define C_SEND(name, src, bytes)                                            \
    do { memcpy(words, (src), (bytes));                                     \
         XCnn_top_Write_##name##_Words(&cnn, 0, words, (bytes) / 4); } while (0)

static void cnn_load(void)
{
    C_SEND(w1, W1_iir, sizeof W1_iir);  C_SEND(b1, B1_iir, sizeof B1_iir);
    C_SEND(w2, W2_iir, sizeof W2_iir);  C_SEND(b2, B2_iir, sizeof B2_iir);
    C_SEND(w3, W3_iir, sizeof W3_iir);  C_SEND(b3, B3_iir, sizeof B3_iir);
    C_SEND(wfc, WFC_iir, sizeof WFC_iir);  C_SEND(bfc, BFC_iir, sizeof BFC_iir);
    XCnn_top_Set_shift1(&cnn, SHIFT1_iir);
    XCnn_top_Set_shift2(&cnn, SHIFT2_iir);
    XCnn_top_Set_shift3(&cnn, SHIFT3_iir);
}

#define S_SEND(name, src, bytes)                                            \
    do { memcpy(words, (src), (bytes));                                     \
         XSnn_top_Write_##name##_Words(&snn, 0, words, (bytes) / 4); } while (0)
#define S_SEND_BIAS(name, src, count)                                       \
    do { for (int i_ = 0; i_ < (count); i_++) words[i_] = (u32)(s32)(src)[i_]; \
         XSnn_top_Write_##name##_Words(&snn, 0, words, (count)); } while (0)

static void snn_load(void)
{
    S_SEND(w1, SW1_iir, sizeof SW1_iir);  S_SEND_BIAS(b1, SB1_iir, S_C1);
    S_SEND(w2, SW2_iir, sizeof SW2_iir);  S_SEND_BIAS(b2, SB2_iir, S_C2);
    S_SEND(w3, SW3_iir, sizeof SW3_iir);  S_SEND_BIAS(b3, SB3_iir, S_C3);
    S_SEND(wfc, SWFC_iir, sizeof SWFC_iir);  S_SEND_BIAS(bfc, SBFC_iir, S_N_CLASS);
    XSnn_top_Set_shift1(&snn, S_SHIFT1_iir);  XSnn_top_Set_th1(&snn, S_TH1_iir);
    XSnn_top_Set_shift2(&snn, S_SHIFT2_iir);  XSnn_top_Set_th2(&snn, S_TH2_iir);
    XSnn_top_Set_shift3(&snn, S_SHIFT3_iir);  XSnn_top_Set_th3(&snn, S_TH3_iir);
}

/* ---------------------------------------------------------------- one drawing through the loaded network */
static int infer_cnn(const signed char *x, long long sc[5])
{
    u32 w[10];
    memcpy(words, x, X_BYTES);
    XCnn_top_Write_x_Words(&cnn, 0, words, X_BYTES / 4);
    XCnn_top_Start(&cnn);
    u32 t = gt_low();
    while (!XCnn_top_IsDone(&cnn))
        if (gt_low() - t > GT_HZ / 10) return -1;
    XCnn_top_Read_scores_Words(&cnn, 0, w, 10);
    for (int c = 0; c < 5; c++) {
        u64 v = ((u64)(w[2 * c + 1] & 0xFFFFU) << 32) | w[2 * c];
        sc[c] = (long long)(v << 16) >> 16;
    }
    return (int)XCnn_top_Get_pred_r(&cnn);
}

static int infer_snn(const signed char *x, long long sc[5])
{
    u32 w[5];
    memcpy(words, x, X_BYTES);
    XSnn_top_Write_x_Words(&snn, 0, words, X_BYTES / 4);
    XSnn_top_Start(&snn);
    u32 t = gt_low();
    while (!XSnn_top_IsDone(&snn))
        if (gt_low() - t > GT_HZ / 10) return -1;
    XSnn_top_Read_scores_Words(&snn, 0, w, 5);
    for (int c = 0; c < 5; c++) sc[c] = (s32)w[c];
    return (int)XSnn_top_Get_pred_r(&snn);
}


/* ===================================================================== robustness tests (board) */
char rb_log[16384];
volatile unsigned rb_len = 0, rb_done = 0, rb_stage = 0, rb_i = 0;

static void rb(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
#include <stdarg.h>
static void rb(const char *fmt, ...)
{
    char line[200];
    va_list ap; va_start(ap, fmt); vsnprintf(line, sizeof line, fmt, ap); va_end(ap);
    printf("%s", line);
    unsigned l = strlen(line);
    if (rb_len + l < sizeof rb_log) { strcpy(rb_log + rb_len, line); rb_len += l; }
}

static int is_idle(int is_snn)  { return is_snn ? XSnn_top_IsIdle(&snn)  : XCnn_top_IsIdle(&cnn); }
static int is_done(int is_snn)  { return is_snn ? XSnn_top_IsDone(&snn)  : XCnn_top_IsDone(&cnn); }

static void write_x(int is_snn, int n)
{
    memcpy(words, TV_X_iir + n * X_BYTES, X_BYTES);
    if (is_snn) XSnn_top_Write_x_Words(&snn, 0, words, X_BYTES / 4);
    else        XCnn_top_Write_x_Words(&cnn, 0, words, X_BYTES / 4);
}
static void start(int is_snn) { if (is_snn) XSnn_top_Start(&snn); else XCnn_top_Start(&cnn); }

/* one complete inference of drawing n, compared with the Python reference; 1 = identical */
static int check_one(int is_snn, int n)
{
    long long sc[5];
    int pred = is_snn ? infer_snn(TV_X_iir + n * X_BYTES, sc) : infer_cnn(TV_X_iir + n * X_BYTES, sc);
    const signed char *rp = is_snn ? STV_PRED_iir : TV_PRED_iir;
    const long long *rs = is_snn ? STV_SCORES_iir : TV_SCORES_iir;
    if (pred != rp[n]) return 0;
    for (int c = 0; c < 5; c++) if (sc[c] != rs[n * 5 + c]) return 0;
    return 1;
}

static int all_good(int is_snn)         /* all 50 drawings */
{
    int bad = 0;
    for (int n = 0; n < N_TESTS; n++) bad += !check_one(is_snn, n);
    return bad;
}

static int wait_done(int is_snn, u32 us)
{
    u32 t = gt_low();
    while (!is_done(is_snn)) if (us_of(gt_low() - t) > us) return 0;
    return 1;
}

static void rp_reset_pulse(void)
{
    gpio_set(G_RESET_N, 0); wait_us(5);
    gpio_set(G_RESET_N, 1); wait_us(5);
}

/* only the scalar configuration registers (shifts, thresholds), not the weight memories */
static void set_scalars(int is_snn)
{
    if (is_snn) {
        XSnn_top_Set_shift1(&snn, S_SHIFT1_iir);  XSnn_top_Set_th1(&snn, S_TH1_iir);
        XSnn_top_Set_shift2(&snn, S_SHIFT2_iir);  XSnn_top_Set_th2(&snn, S_TH2_iir);
        XSnn_top_Set_shift3(&snn, S_SHIFT3_iir);  XSnn_top_Set_th3(&snn, S_TH3_iir);
    } else {
        XCnn_top_Set_shift1(&cnn, SHIFT1_iir);
        XCnn_top_Set_shift2(&cnn, SHIFT2_iir);
        XCnn_top_Set_shift3(&cnn, SHIFT3_iir);
    }
}

static int test_net(int is_snn)
{
    const char *nm = is_snn ? "SNN" : "CNN";
    int fails = 0, bad;

    rb_stage = is_snn ? 10 : 20;
    /* A: baseline */
    bad = all_good(is_snn);
    rb("RB,net=%s,test=baseline,cases=50,bad=%d\n", nm, bad); fails += bad;

    rb_stage = (is_snn ? 10 : 20) + 1;
    /* B: reset of the region while an inference runs (delay sweeps the whole 650 us run) */
    int not_idle = 0, bad_reset = 0, bad_scalars = 0, bad_reload = 0;
    for (int n = 0; n < N_TESTS; n++) {
        rb_i = n;
        write_x(is_snn, n);
        start(is_snn);
        wait_us((n * 13) % 760);
        rp_reset_pulse();
        not_idle += !is_idle(is_snn);
        if (!check_one(is_snn, n)) {                 /* what did the reset erase? */
            bad_reset++;
            set_scalars(is_snn);                     /* first only the shifts / thresholds */
            if (!check_one(is_snn, n)) {
                bad_scalars++;
                if (is_snn) snn_load(); else cnn_load();   /* then everything, weights included */
                bad_reload += !check_one(is_snn, n);
            }
        }
    }
    rb("RB,net=%s,test=reset_while_running,cases=50,not_idle_after_reset=%d,bad_after_reset=%d,still_bad_after_rewriting_only_shifts_thresholds=%d,still_bad_after_full_weight_reload=%d\n",
       nm, not_idle, bad_reset, bad_scalars, bad_reload);
    fails += bad_reload;

    rb_stage = (is_snn ? 10 : 20) + 2;
    /* C: second start while busy */
    int bad_c = 0, first_done = 0, second_run = 0, n_c = 0;
    for (int n = 0; n < N_TESTS; n += 5) {
        write_x(is_snn, n);
        start(is_snn); wait_us(50); start(is_snn);
        first_done += wait_done(is_snn, 100000U);
        second_run += wait_done(is_snn, 20000U);     /* a second run would finish within 20 ms */
        n_c++;
        bad_c += !check_one(is_snn, (n + 7) % N_TESTS);
    }
    rb("RB,net=%s,test=start_while_busy,cases=%d,first_run_done=%d,second_run_started=%d,bad_next_inference=%d\n", nm, n_c, first_done, second_run, bad_c);
    fails += bad_c + (n_c - first_done);

    rb_stage = (is_snn ? 10 : 20) + 3;
    /* D: result registers read before the inference is done (stale values, must not hang or damage the run) */
    int bad_d = 0, n_d = 0, early_done = 0;
    for (int n = 0; n < N_TESTS; n += 5) {
        write_x(is_snn, n);
        start(is_snn);
        u32 d0 = is_snn ? XSnn_top_Get_pred_r(&snn) : XCnn_top_Get_pred_r(&cnn);
        u32 w[10];
        if (is_snn) XSnn_top_Read_scores_Words(&snn, 0, w, 5); else XCnn_top_Read_scores_Words(&cnn, 0, w, 10);
        early_done += is_done(is_snn);
        (void)d0;
        wait_done(is_snn, 100000U);
        n_d++;
        bad_d += !check_one(is_snn, n);
    }
    rb("RB,net=%s,test=early_read,cases=%d,already_done_at_early_read=%d,bad_next_inference=%d\n", nm, n_d, early_done, bad_d);
    fails += bad_d;

    rb_stage = (is_snn ? 10 : 20) + 4;
    /* E: reload of this region (shutdown, decouple, PCAP, restart) while an inference runs */
    int bad_e = 0, swap_fail = 0;
    swap_t s;
    for (int k = 0; k < 3; k++) {
        write_x(is_snn, k * 7);
        start(is_snn);
        wait_us(100 + 200 * k);
        if (!swap_to(is_snn ? snn_bin : cnn_bin, is_snn ? SNN_BIN_SIZE : CNN_BIN_SIZE, &s)) { swap_fail++; continue; }
        if (is_snn) snn_load(); else cnn_load();
        bad_e += all_good(is_snn);
    }
    rb("RB,net=%s,test=swap_while_running,cases=3,swap_failed=%d,bad_after_swap=%d\n", nm, swap_fail, bad_e);
    fails += bad_e + swap_fail;
    return fails;
}

int main(void)
{
    init_platform();
    gt_enable();
    if (XGpio_Initialize(&gpio, DFX_GPIO) != XST_SUCCESS) { rb("RB,error=gpio\n"); return 1; }
    XGpio_SetDataDirection(&gpio, 1, 0x0U);
    XGpio_SetDataDirection(&gpio, 2, 0x3U);
    XGpio_DiscreteWrite(&gpio, 1, gpio_out);
    if (!pcap_init()) { rb("RB,error=pcap\n"); return 1; }
    XSnn_top_Config scfg = {0};  scfg.Control_BaseAddress = NN_BASE;
    XCnn_top_Config ccfg = {0};  ccfg.Control_BaseAddress = NN_BASE;
    XSnn_top_CfgInitialize(&snn, &scfg);
    XCnn_top_CfgInitialize(&cnn, &ccfg);

    int fails = 0;
    swap_t s;
    if (!swap_to(snn_bin, SNN_BIN_SIZE, &s)) { rb("RB,error=swap_snn\n"); return 1; }
    snn_load();
    fails += test_net(1);
    if (!swap_to(cnn_bin, CNN_BIN_SIZE, &s)) { rb("RB,error=swap_cnn\n"); return 1; }
    cnn_load();
    fails += test_net(0);
    rb("RB,summary,fails=%d\n", fails);
    rb_done = 1;
    while (1) { }
}
