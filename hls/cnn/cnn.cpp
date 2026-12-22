// Pipelined version. Same arithmetic as cnn_baseline.cpp; must match int_forward() in
// python/export_hls_cnn.py bit for bit.
//
// Every clock cycle a conv layer takes PAR_IN input channels x 5 taps (PAR_IN*5 multipliers).
// PAR_IN is 1 or 2, set with -DPAR_IN=2 (see hls_par2.cfg).
#include "cnn.h"

#ifndef PAR_IN
#define PAR_IN 1
#endif

// Convolution (zero padded), round, ReLU, saturate, then max pool by 4.
template <int CIN, int COUT, int LEN>
static void conv_pool(const data_t in[CIN][LEN], const weight_t w[COUT][CIN][KSIZE],
                      const acc_t b[COUT], int shift, data_t out[COUT][LEN / POOL]) {
    const int NOUT = LEN / POOL;                 // a leftover part window is dropped
    const acc_t half = acc_t(1) << (shift - 1);  // for rounding
    acc_t acc = 0;
    data_t best = 0;

out_ch:
    for (int o = 0; o < COUT; o++) {
    time:
        for (int t = 0; t < NOUT * POOL; t++) {
        group:
            for (int g = 0; g < CIN / PAR_IN; g++) {
// the three loops form one perfect nest, so the pipeline runs on without gaps
#pragma HLS PIPELINE II=1
                acc_t sum = (g == 0) ? b[o] : acc;
            par:
                for (int p = 0; p < PAR_IN; p++) {
#pragma HLS UNROLL
                    int i = g * PAR_IN + p;
                taps:
                    for (int k = 0; k < KSIZE; k++) {
#pragma HLS UNROLL
                        int s = t + k - PAD;
                        data_t v = (s >= 0 && s < LEN) ? in[i][s] : data_t(0);
                        sum += w[o][i][k] * v;
                    }
                }
                acc = sum;
                if (g == CIN / PAR_IN - 1) {     // output sample finished
                    acc_t y = (sum + half) >> shift;
                    data_t a = (y < 0) ? data_t(0) : (y > 32767) ? data_t(32767) : data_t(y);
                    if (t % POOL == 0 || a > best)
                        best = a;
                    if (t % POOL == POOL - 1)
                        out[o][t / POOL] = best;
                }
            }
        }
    }
}

// Dense layer on the flattened features; keeps the raw sums and picks the largest.
static void dense(const data_t in[C3][L3], const weight_t w[N_CLASS * N_DENSE],
                  const acc_t b[N_CLASS], acc_t scores[N_CLASS], int *pred) {
    acc_t best = 0, acc = 0;
    int best_class = 0, n = 0;
classes:
    for (int c = 0; c < N_CLASS; c++) {
    channels:
        for (int i = 0; i < C3; i++) {
        steps:
            for (int t = 0; t < L3; t++) {
#pragma HLS PIPELINE II=1
                acc_t sum = (i == 0 && t == 0) ? b[c] : acc;
                sum += w[n++] * in[i][t];
                acc = sum;
                if (i == C3 - 1 && t == L3 - 1) {
                    scores[c] = sum;
                    if (c == 0 || sum > best) {  // ties go to the lower class, like argmax
                        best = sum;
                        best_class = c;
                    }
                }
            }
        }
    }
    *pred = best_class;
}

// The weights arrive in simple flat memories (easy for the PS to write). They are copied into
// memories split by tap and channel so that several can be read in the same cycle.
template <int CIN, int COUT>
static void copy_weights(const weight_t src[COUT * CIN * KSIZE], weight_t dst[COUT][CIN][KSIZE]) {
    int n = 0;
copy_o:
    for (int o = 0; o < COUT; o++)
    copy_i:
        for (int i = 0; i < CIN; i++)
        copy_k:
            for (int k = 0; k < KSIZE; k++) {
#pragma HLS PIPELINE II=1
                dst[o][i][k] = src[n++];
            }
}

void cnn_top(const input_t x[C0 * L0],
             const weight_t w1[C1 * C0 * KSIZE], const acc_t b1[C1], int shift1,
             const weight_t w2[C2 * C1 * KSIZE], const acc_t b2[C2], int shift2,
             const weight_t w3[C3 * C2 * KSIZE], const acc_t b3[C3], int shift3,
             const weight_t wfc[N_CLASS * N_DENSE], const acc_t bfc[N_CLASS],
             acc_t scores[N_CLASS], int *pred) {
// everything is reached by the PS over one AXI-Lite port
#pragma HLS INTERFACE s_axilite port=x
#pragma HLS INTERFACE s_axilite port=w1
#pragma HLS INTERFACE s_axilite port=b1
#pragma HLS INTERFACE s_axilite port=shift1
#pragma HLS INTERFACE s_axilite port=w2
#pragma HLS INTERFACE s_axilite port=b2
#pragma HLS INTERFACE s_axilite port=shift2
#pragma HLS INTERFACE s_axilite port=w3
#pragma HLS INTERFACE s_axilite port=b3
#pragma HLS INTERFACE s_axilite port=shift3
#pragma HLS INTERFACE s_axilite port=wfc
#pragma HLS INTERFACE s_axilite port=bfc
#pragma HLS INTERFACE s_axilite port=scores
#pragma HLS INTERFACE s_axilite port=pred
#pragma HLS INTERFACE s_axilite port=return

    data_t a0[C0][L0];
    data_t a1[C1][L1];
    data_t a2[C2][L2];
    data_t a3[C3][L3];
// 8 banks along time: the 5 neighbouring samples can be read together
#pragma HLS ARRAY_PARTITION variable=a0 type=cyclic factor=PAR_IN dim=1
#pragma HLS ARRAY_PARTITION variable=a0 type=cyclic factor=8 dim=2
#pragma HLS ARRAY_PARTITION variable=a1 type=cyclic factor=PAR_IN dim=1
#pragma HLS ARRAY_PARTITION variable=a1 type=cyclic factor=8 dim=2
#pragma HLS ARRAY_PARTITION variable=a2 type=cyclic factor=PAR_IN dim=1
#pragma HLS ARRAY_PARTITION variable=a2 type=cyclic factor=8 dim=2

    weight_t lw1[C1][C0][KSIZE];
    weight_t lw2[C2][C1][KSIZE];
    weight_t lw3[C3][C2][KSIZE];
#pragma HLS ARRAY_PARTITION variable=lw1 type=complete dim=3
#pragma HLS ARRAY_PARTITION variable=lw1 type=cyclic factor=PAR_IN dim=2
#pragma HLS ARRAY_PARTITION variable=lw2 type=complete dim=3
#pragma HLS ARRAY_PARTITION variable=lw2 type=cyclic factor=PAR_IN dim=2
#pragma HLS ARRAY_PARTITION variable=lw3 type=complete dim=3
#pragma HLS ARRAY_PARTITION variable=lw3 type=cyclic factor=PAR_IN dim=2

    copy_weights<C0, C1>(w1, lw1);
    copy_weights<C1, C2>(w2, lw2);
    copy_weights<C2, C3>(w3, lw3);

    int n = 0;
load_ch:
    for (int i = 0; i < C0; i++)
    load_t:
        for (int t = 0; t < L0; t++) {
#pragma HLS PIPELINE II=1
            a0[i][t] = data_t(x[n++]) << 8;      // int8 -> 16-bit with 15 fraction bits
        }

    conv_pool<C0, C1, L0>(a0, lw1, b1, shift1, a1);
    conv_pool<C1, C2, L1>(a1, lw2, b2, shift2, a2);
    conv_pool<C2, C3, L2>(a2, lw3, b3, shift3, a3);
    dense(a3, wfc, bfc, scores, pred);
}
