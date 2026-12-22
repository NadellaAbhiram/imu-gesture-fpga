/*
 * preprocess.h  -  the same integer steps as python/gesture_data.py, in C.
 *
 *   raw counts [n][6] -> minus rest offset -> filter (raw / FIR / IIR) -> find start of motion
 *   -> 416-sample window -> int8, stored [channel][time] as the CNN expects.
 *
 * Right shifts of negative numbers must round downwards (arithmetic shift), as GCC does.
 */
#ifndef PREPROCESS_H
#define PREPROCESS_H

#include <stdint.h>

#define PP_MAX_N      540               /* longest recording */
#define PP_T          416               /* window: 4 s at 104 Hz */
#define PP_PRE        16                /* samples kept before the start of motion */
#define PP_CH         6                 /* ax ay az gx gy gz */

enum { PP_RAW = 0, PP_FIR = 1, PP_IIR = 2, PP_NFILT = 3 };

#define FIR_TAPS      31
#define FIR_Q         15
static const int32_t FIR_B[FIR_TAPS] = {
    20, 55, 96, 120, 78, -77, -344, -635, -774, -550, 193, 1463, 3072, 4672, 5853, 6288,
    5853, 4672, 3072, 1463, 193, -550, -774, -635, -344, -77, 78, 120, 96, 55, 20 };

#define IIR_Q         14
#define IIR_FRAC      8                 /* extra fraction bits kept in the output state */
static const int32_t IIR_B[3] = { 1035, 2069, 1035 };
static const int32_t IIR_A1 = -19239, IIR_A2 = 6994;

static const int PP_SHIFT[PP_CH] = { 7, 7, 6, 5, 5, 8 };     /* int8 = counts >> shift */
#define ONSET_ACC     246               /* 0.03 g */
#define ONSET_GZ      571               /* 5 deg/s */

static int32_t pp_x[PP_MAX_N][PP_CH];   /* offset removed and filtered */

/* rest offset = mean of the first 8 samples (board still) */
static void pp_offset(const int16_t raw[][PP_CH], int n)
{
    for (int c = 0; c < PP_CH; c++) {
        int32_t sum = 0;
        for (int i = 0; i < 8; i++) sum += raw[i][c];
        int32_t off = (sum + 4) >> 3;
        for (int i = 0; i < n; i++) pp_x[i][c] = raw[i][c] - off;
    }
}

static void pp_fir(int n)
{
    static int32_t in[PP_MAX_N];
    for (int c = 0; c < PP_CH; c++) {
        for (int i = 0; i < n; i++) in[i] = pp_x[i][c];
        for (int i = 0; i < n; i++) {
            int64_t acc = 0;                              /* sum all products first ... */
            for (int k = 0; k < FIR_TAPS && k <= i; k++)
                acc += (int64_t)FIR_B[k] * in[i - k];
            pp_x[i][c] = (int32_t)((acc + (1 << (FIR_Q - 1))) >> FIR_Q);   /* ... then round once */
        }
    }
}

static void pp_iir(int n)
{
    for (int c = 0; c < PP_CH; c++) {
        int64_t x1 = 0, x2 = 0, y1 = 0, y2 = 0;
        for (int i = 0; i < n; i++) {
            int64_t x0 = (int64_t)pp_x[i][c] * (1 << IIR_FRAC);
            int64_t y0 = (IIR_B[0] * x0 + IIR_B[1] * x1 + IIR_B[2] * x2
                          - IIR_A1 * y1 - IIR_A2 * y2 + (1 << (IIR_Q - 1))) >> IIR_Q;
            pp_x[i][c] = (int32_t)((y0 + (1 << (IIR_FRAC - 1))) >> IIR_FRAC);
            x2 = x1; x1 = x0; y2 = y1; y1 = y0;
        }
    }
}

/* first sample where 4 of the last 7 samples show motion (0 if the board never moves) */
static int pp_onset(int n)
{
    int history = 0, count = 0;          /* history = motion flags of the last 7 samples */
    for (int i = 0; i < n; i++) {
        int32_t ax = pp_x[i][0], ay = pp_x[i][1], gz = pp_x[i][5];
        int moving = ((ax < 0 ? -ax : ax) + (ay < 0 ? -ay : ay) > ONSET_ACC) ||
                     ((gz < 0 ? -gz : gz) > ONSET_GZ);
        count += moving - ((history >> 6) & 1);
        history = ((history << 1) | moving) & 0x7F;
        if (count >= 4) return (i - 6 > 0) ? i - 6 : 0;
    }
    return 0;
}

/* raw: n samples (8 <= n <= PP_MAX_N).  out: int8 [channel][time]. Returns the start of motion. */
static int preprocess(const int16_t raw[][PP_CH], int n, int filter, int8_t out[PP_CH * PP_T])
{
    pp_offset(raw, n);
    if (filter == PP_FIR) pp_fir(n);
    else if (filter == PP_IIR) pp_iir(n);

    int start = pp_onset(n);
    int s = (start - PP_PRE > 0) ? start - PP_PRE : 0;

    for (int c = 0; c < PP_CH; c++) {
        for (int t = 0; t < PP_T; t++) {
            int32_t v = (s + t < n) ? pp_x[s + t][c] : 0;          /* zero = board at rest */
            v = (v + (1 << (PP_SHIFT[c] - 1))) >> PP_SHIFT[c];
            out[c * PP_T + t] = (int8_t)(v < -128 ? -128 : v > 127 ? 127 : v);
        }
    }
    return start;
}

#endif
