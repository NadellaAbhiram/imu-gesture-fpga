/*
 * record_main.c  -  gesture recording firmware (final project), PYNQ-Z2, bare metal on the PS.
 *
 * What it does
 *   * BTN1 (btn[1]) cycles the shape:  idle -> circle -> square -> triangle -> stroke -> idle ...
 *     (ignored while recording)
 *   * BTN0 (btn[0]) starts a recording, press again to stop.
 *   * LD0..LD3 show the shape (one LED each: circle, square, triangle, stroke; idle = all four lit).
 *     The RGB LED4 is red while recording.
 *   * While recording the CPU only samples the IMU (through the PL, as in Assignment 1) at a fixed rate and
 *     stores the samples with a timestamp in RAM. Nothing is printed during the recording, so the UART can
 *     never disturb the timing. After the stop the whole recording is sent over the UART.
 *   * The laptop script record_gestures.py turns that text into one CSV file per recording.
 *   * Keyboard backup (one letter from the laptop): s = start/stop, n = next shape, ? = status.
 *
 * UART text (921600 8N1, set in uart_set_baud), one item per line:
 *   INFO,fw=record_v2,sample_hz=104,gt_hz=<timer frequency>,hw=<0 ours | 1 partner>
 *   CLASS,<number>,<name>
 *   REC_START,<class number>,<name>
 *   REC_STOP,<samples>                       (sent immediately when you stop)
 *   REC_DISCARD,<samples>                    (shorter than MIN_SAMPLES: not sent)
 *   REC_BEGIN,<class number>,<name>,<samples>
 *   D,<index>,<t_us>,<ax>,<ay>,<az>,<gx>,<gy>,<gz>     raw 16-bit sensor counts, t_us since start
 *   REC_END,<samples>,<duration_us>,<timeouts>
 *
 * IMU settings (from the Assignment 1 hardware): 104 Hz output rate, accel +-4 g (0.122 mg/count),
 * gyro +-250 dps (8.75 mdps/count). The samples are polled every 1/SAMPLE_HZ s from the A9 global timer.
 *
 * Hardware needed (see add_buttons.tcl): AXI GPIO at 0x41200000, channel 1 = 2 button inputs,
 * channel 2 = 5 LED outputs.  BRAM controller at 0x40000000 as in Assignment 1.
 */
#include <stdio.h>
#include <stdint.h>
#include "platform.h"
#include "xparameters.h"
#include "xuartps_hw.h"
#include "xil_io.h"

/* ---- which FPGA design is on the board: 0 = ours (done = word 0 becomes 0), 1 = teammate's (done = 0x10) ---- */
#define HW_PARTNER    0

/* ---- addresses ---- */
#define BRAM_BASE     0x40000000U
#ifndef GPIO_BASE
#  ifdef XPAR_AXI_GPIO_0_BASEADDR
#    define GPIO_BASE XPAR_AXI_GPIO_0_BASEADDR
#  else
#    define GPIO_BASE 0x41200000U
#  endif
#endif
#define GPIO1_DATA    0x00U
#define GPIO1_TRI     0x04U
#define GPIO2_DATA    0x08U
#define GPIO2_TRI     0x0CU

#define UART_BASE     XPAR_XUARTPS_0_BASEADDR

/* ---- A9 global timer (counts at CPU clock / 2) ---- */
#define GT_BASE       0xF8F00200U
#ifndef GT_HZ
#  define GT_HZ       325000000ULL      /* CPU 650 MHz / 2. Change if the CPU clock is different (see INFO line) */
#endif

/* ---- sampling ---- */
#define SAMPLE_HZ     104U
#define MAX_SAMPLES   540U              /* 5.2 s at 104 Hz: backstop. The laptop window stops at 5.0 s first (so its stop key never lands on an idle board) */
#define BOARD_BUTTONS 0                 /* 0 = start/stop/shape only from the laptop (a button press shakes the board); 1 = buttons work too */
#define MIN_SAMPLES   52U               /* 0.5 s: shorter recordings are treated as an accidental press */
#define DEBOUNCE_US   20000U
#define TIMEOUT_US    20000U            /* longest wait for the FPGA to deliver one sample */

/* ---- BRAM words (Assignment 1 layout) ---- */
#define BRAM_WORD(n)  (BRAM_BASE + 4U * (n))
#define W_CMD 0
#define W_AX  1
#define W_AY  2
#define W_AZ  3
#define W_GX  4
#define W_GY  5
#define W_GZ  6
#define MODE_BOTH 0x3U                  /* accel + gyro */
#define REQ       0x4U
#if HW_PARTNER
#  define CMD_REQUEST() (1U)
#  define CMD_BUSY()    (Xil_In32(BRAM_WORD(W_CMD)) != 0x10U)
#else
#  define CMD_REQUEST() (MODE_BOTH | REQ)
#  define CMD_BUSY()    (Xil_In32(BRAM_WORD(W_CMD)) != 0U)
#endif
#define VALUE(w)      ((int32_t)(int16_t)Xil_In32(BRAM_WORD(w)))   /* sign-extends our 32-bit and the partner's 16-bit words */

/* ---- shapes ---- */
#define N_CLASSES 5
static const char *class_name[N_CLASSES] = { "idle", "circle", "square", "triangle", "stroke" };
static const uint32_t class_leds[N_CLASSES] = { 0x0F, 0x01, 0x02, 0x04, 0x08 };
#define LED_REC 0x10U

typedef struct { uint32_t t_us; int16_t v[6]; } sample_t;
static sample_t buf[MAX_SAMPLES];

static uint32_t cur_class = 0;
static int      recording = 0;

/* ---------------------------------------------------------------- timer */
static void gt_enable(void) { Xil_Out32(GT_BASE + 0x08U, Xil_In32(GT_BASE + 0x08U) | 1U); }

static uint64_t gt_now(void)
{
    uint32_t hi, lo, hi2;
    do {
        hi  = Xil_In32(GT_BASE + 4U);
        lo  = Xil_In32(GT_BASE + 0U);
        hi2 = Xil_In32(GT_BASE + 4U);
    } while (hi != hi2);
    return ((uint64_t)hi << 32) | lo;
}

static uint32_t ticks_to_us(uint64_t ticks) { return (uint32_t)((ticks * 1000000ULL) / GT_HZ); }

/* ---------------------------------------------------------------- LEDs and buttons */
static void leds_update(void)
{
    uint32_t v = class_leds[cur_class] | (recording ? LED_REC : 0U);
    Xil_Out32(GPIO_BASE + GPIO2_DATA, v);
}

static uint32_t btn_raw(void) { return Xil_In32(GPIO_BASE + GPIO1_DATA) & 0x3U; }

/* debounced rising edges: bit 0 = BTN0 pressed, bit 1 = BTN1 pressed (one call = at most one event per button) */
static uint32_t btn_events(void)
{
    static uint32_t stable = 0, last_raw = 0;
    static uint64_t changed_at = 0;
    uint32_t raw = btn_raw();
    uint64_t now = gt_now();
    uint32_t ev = 0;

    if (raw != last_raw) {
        last_raw = raw;
        changed_at = now;
    } else if (raw != stable && ticks_to_us(now - changed_at) >= DEBOUNCE_US) {
        ev = raw & ~stable;                 /* newly pressed buttons */
        stable = raw;
    }
    return ev;
}

/* ---------------------------------------------------------------- UART speed
 * Baud = UART_CCLK / (CD x (BDIV+1)). ps7_init sets 115200 with CD=124, BDIV=6, so CCLK = 100 MHz.
 * 921600: BDIV=3, CD=27 gives 925926 baud (0.5 % off). The logger on the laptop must use the same speed. */
#define UART_SET_BAUD 0                 /* 1 = switch the UART speed at start-up. NOT WORKING (board goes silent), see session log */
#define UART_CCLK     100000000U
#define UART_BAUD     115200U           /* 115200 to go back to the old speed */
static void uart_set_baud(uint32_t baud)
{
    uint32_t bdiv = 3U;
    uint32_t cd = (UART_CCLK / (bdiv + 1U) + baud / 2U) / baud;
    while (!(XUartPs_ReadReg(UART_BASE, XUARTPS_SR_OFFSET) & XUARTPS_SR_TXEMPTY)) { }   /* let pending text leave */
    for (volatile int i = 0; i < 20000; i++) { }                                         /* last byte in the shift register */
    XUartPs_WriteReg(UART_BASE, XUARTPS_CR_OFFSET, XUARTPS_CR_TX_DIS | XUARTPS_CR_RX_DIS);
    XUartPs_WriteReg(UART_BASE, XUARTPS_BAUDGEN_OFFSET, cd);
    XUartPs_WriteReg(UART_BASE, XUARTPS_BAUDDIV_OFFSET, bdiv);
    XUartPs_WriteReg(UART_BASE, XUARTPS_CR_OFFSET, XUARTPS_CR_TXRST | XUARTPS_CR_RXRST);
    XUartPs_WriteReg(UART_BASE, XUARTPS_CR_OFFSET, XUARTPS_CR_TX_EN | XUARTPS_CR_RX_EN);
}

/* ---------------------------------------------------------------- UART helpers */
static int uart_get_nonblocking(void)
{
    if (XUartPs_IsReceiveData(UART_BASE))
        return (int)XUartPs_ReadReg(UART_BASE, XUARTPS_FIFO_OFFSET) & 0xFF;
    return -1;
}

static void print_class(void) { printf("CLASS,%u,%s\r\n", (unsigned)cur_class, class_name[cur_class]); }

/* ---------------------------------------------------------------- IMU sample */
static int read_sample(int16_t out[6])
{
    uint64_t start = gt_now();
    Xil_Out32(BRAM_WORD(W_CMD), CMD_REQUEST());
    while (CMD_BUSY()) {                             /* the FPGA clears word 0 when the sample is ready */
        if (ticks_to_us(gt_now() - start) > TIMEOUT_US) {
            Xil_Out32(BRAM_WORD(W_CMD), 0);          /* withdraw the request */
            return 0;
        }
    }
    out[0] = (int16_t)VALUE(W_AX); out[1] = (int16_t)VALUE(W_AY); out[2] = (int16_t)VALUE(W_AZ);
    out[3] = (int16_t)VALUE(W_GX); out[4] = (int16_t)VALUE(W_GY); out[5] = (int16_t)VALUE(W_GZ);
    return 1;
}

/* ---------------------------------------------------------------- one recording */
static void do_recording(void)
{
    uint32_t n = 0, timeouts = 0;
    const uint64_t period = GT_HZ / SAMPLE_HZ;
    uint64_t t0, next;

    recording = 1;
    leds_update();
    printf("REC_START,%u,%s\r\n", (unsigned)cur_class, class_name[cur_class]);

    /* let the start line leave the UART before the first sample (about 3 ms) */
    t0 = gt_now();
    while (ticks_to_us(gt_now() - t0) < 4000U) { }

    t0 = gt_now();
    next = t0;
    btn_events();                                               /* drop any pending event */

    while (1) {
        uint64_t now = gt_now();
        uint32_t ev = btn_events() & (BOARD_BUTTONS ? 3U : 0U);
        int c = uart_get_nonblocking();
        if ((ev & 1U) || c == 's')
            break;                                              /* stop */
        if (n >= MAX_SAMPLES)
            break;                                              /* buffer full: automatic stop */
        if (now >= next) {
            int16_t v[6];
            uint32_t t_us = ticks_to_us(now - t0);
            next += period;
            if (read_sample(v)) {
                buf[n].t_us = t_us;
                for (int i = 0; i < 6; i++) buf[n].v[i] = v[i];
                n++;
            } else {
                timeouts++;
            }
        }
    }

    uint32_t dur_us = ticks_to_us(gt_now() - t0);
    recording = 0;
    leds_update();
    printf("REC_STOP,%u\r\n", (unsigned)n);

    if (n < MIN_SAMPLES) {
        printf("REC_DISCARD,%u\r\n", (unsigned)n);
        return;
    }

    printf("REC_BEGIN,%u,%s,%u\r\n", (unsigned)cur_class, class_name[cur_class], (unsigned)n);
    for (uint32_t i = 0; i < n; i++) {
        printf("D,%u,%u,%d,%d,%d,%d,%d,%d\r\n", (unsigned)i, (unsigned)buf[i].t_us,
               buf[i].v[0], buf[i].v[1], buf[i].v[2], buf[i].v[3], buf[i].v[4], buf[i].v[5]);
    }
    printf("REC_END,%u,%u,%u\r\n", (unsigned)n, (unsigned)dur_us, (unsigned)timeouts);
}

/* ---------------------------------------------------------------- main */
int main(void)
{
    init_platform();
    gt_enable();

    Xil_Out32(GPIO_BASE + GPIO1_TRI, 0x3U);     /* channel 1: inputs */
    Xil_Out32(GPIO_BASE + GPIO2_TRI, 0x0U);     /* channel 2: outputs */
    Xil_Out32(BRAM_WORD(W_CMD), 0);             /* no request pending */
    leds_update();

#if UART_SET_BAUD
    uart_set_baud(UART_BAUD);
#endif
    printf("\r\nINFO,fw=record_v2,sample_hz=%u,gt_hz=%u,hw=%d\r\n", (unsigned)SAMPLE_HZ, (unsigned)GT_HZ, HW_PARTNER);
    print_class();

    while (1) {
        uint32_t ev = btn_events() & (BOARD_BUTTONS ? 3U : 0U);
        int c = uart_get_nonblocking();

        if ((ev & 2U) || c == 'n') {
            cur_class = (cur_class + 1U) % N_CLASSES;
            leds_update();
            print_class();
        }
        if ((ev & 1U) || c == 's')
            do_recording();
        if (c == '?') {
            printf("INFO,fw=record_v2,sample_hz=%u,gt_hz=%u,hw=%d\r\n", (unsigned)SAMPLE_HZ, (unsigned)GT_HZ, HW_PARTNER);
            print_class();
        }
    }

    cleanup_platform();
    return 0;
}
