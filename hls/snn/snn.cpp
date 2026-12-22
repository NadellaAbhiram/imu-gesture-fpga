// Pipelined SNN. Must match int_forward() in python/export_hls_snn.py bit for bit.
//
// A spike count is at most 4, so "weight x count" is built from shifts and adds: no multipliers (DSPs).
// Every clock cycle a conv layer takes PAR_IN input channels x 7 taps.
// PAR_IN is 1, 2 or 4, set with -DPAR_IN=4 (see hls_par4.cfg).
#include "snn.h"

#ifndef PAR_IN
#define PAR_IN 1
#endif

typedef ap_int<19> term_t;      // weight x count
typedef ap_int<24> sum_t;       // running sum (22 bits are needed)

static term_t times(weight_t w, count_t c) {
#pragma HLS INLINE
    term_t a = c[0] ? term_t(w) : term_t(0);
    term_t b = c[1] ? term_t(term_t(w) << 1) : term_t(0);
    term_t d = c[2] ? term_t(term_t(w) << 2) : term_t(0);
    return a + b + d;
}

// Sigma-delta encoder: 6 signals -> 12 spike trains (channels 0..5 "up", 6..11 "down").
static void encode(const input_t x[6 * S_L0], count_t s[S_C0][S_L0], int &n_spikes) {
    int total = 0;
    ap_int<10> acc = 0;
    int n = 0;
enc_ch:
    for (int i = 0; i < 6; i++)
    enc_t:
        for (int t = 0; t < S_L0; t++) {
#pragma HLS PIPELINE
            ap_int<10> a = (t == 0) ? ap_int<10>(0) : acc;
            a += x[n++];
            if (a > 2 * S_STEP)
                a = 2 * S_STEP;
            if (a < -2 * S_STEP)
                a = -2 * S_STEP;
            bool up = a >= S_STEP, down = a <= -S_STEP;
            if (up)
                a -= S_STEP;
            else if (down)
                a += S_STEP;
            acc = a;
            s[i][t] = up;
            s[i + 6][t] = down;
            total += (up || down) ? 1 : 0;
        }
    n_spikes = total;
}

// Convolution (zero padded), one leaky integrate-and-fire neuron per output channel, spike count over 4 steps.
// Time is the outer loop: all output channels do step t before any does step t+1. A neuron is therefore
// touched again only COUT*CIN/PAR_IN cycles later, so its update can take several pipeline stages.
template <int CIN, int COUT, int LEN>
static void conv_lif_pool(const count_t in[CIN][LEN], const weight_t w[COUT][CIN][S_KSIZE],
                          const acc_t b[COUT], int shift, int th, count_t out[COUT][LEN / S_POOL],
                          int &n_spikes) {
    const int NOUT = LEN / S_POOL;               // a leftover part window is dropped
    const sum_t half = sum_t(1) << (shift - 1);  // for rounding
    mem_t v[COUT];                               // membrane of each output channel
    count_t count[COUT];                         // its spikes in the current window of 4
    sum_t acc = 0;
    int total = 0;
#pragma HLS DEPENDENCE variable=v type=inter dependent=false
#pragma HLS DEPENDENCE variable=count type=inter dependent=false

time:
    for (int t = 0; t < LEN; t++) {
    out_ch:
        for (int o = 0; o < COUT; o++) {
        group:
            for (int g = 0; g < CIN / PAR_IN; g++) {
// the three loops form one perfect nest, so the pipeline runs on without gaps
#pragma HLS PIPELINE II=1
                sum_t part = 0;
            par:
                for (int p = 0; p < PAR_IN; p++) {
#pragma HLS UNROLL
                    int i = g * PAR_IN + p;
                taps:
                    for (int k = 0; k < S_KSIZE; k++) {
#pragma HLS UNROLL
                        int s = t + k - S_PAD;
                        count_t c = (s >= 0 && s < LEN) ? in[i][s] : count_t(0);
                        part += times(w[o][i][k], c);
                    }
                }
                sum_t sum = ((g == 0) ? sum_t(b[o]) : acc) + part;
                acc = sum;
                if (g == CIN / PAR_IN - 1) {     // input current of this time step is complete
                    sum_t cur = (sum + half) >> shift;
                    mem_t old = (t == 0) ? mem_t(0) : v[o];
                    mem_t leak = (ap_int<18>(old) + (1 << (S_LEAK - 1))) >> S_LEAK;
                    ap_int<26> u = ap_int<26>(old) - leak + cur;
                    if (u > MEM_MAX)
                        u = MEM_MAX;
                    if (u < MEM_MIN)
                        u = MEM_MIN;
                    bool fire = u > th;
                    v[o] = fire ? mem_t(u - th) : mem_t(u);
                    total += fire ? 1 : 0;
                    count_t n = (t % S_POOL == 0) ? count_t(0) : count[o];
                    n += fire ? 1 : 0;
                    count[o] = n;
                    if (t % S_POOL == S_POOL - 1 && t / S_POOL < NOUT)
                        out[o][t / S_POOL] = n;
                }
            }
        }
    }
    n_spikes = total;
}

// Dense layer on the spike counts; keeps the raw sums and picks the largest.
static void dense(const count_t in[S_C3][S_L3], const weight_t w[S_N_CLASS * S_N_DENSE],
                  const acc_t b[S_N_CLASS], acc_t scores[S_N_CLASS], int *pred) {
    acc_t best = 0;
    sum_t acc = 0;
    int best_class = 0, n = 0;
classes:
    for (int c = 0; c < S_N_CLASS; c++) {
    channels:
        for (int i = 0; i < S_C3; i++) {
        steps:
            for (int t = 0; t < S_L3; t++) {
#pragma HLS PIPELINE II=1
                sum_t sum = (i == 0 && t == 0) ? sum_t(b[c]) : acc;
                sum += times(w[n++], in[i][t]);
                acc = sum;
                if (i == S_C3 - 1 && t == S_L3 - 1) {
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
static void copy_weights(const weight_t src[COUT * CIN * S_KSIZE], weight_t dst[COUT][CIN][S_KSIZE]) {
    int n = 0;
copy_o:
    for (int o = 0; o < COUT; o++)
    copy_i:
        for (int i = 0; i < CIN; i++)
        copy_k:
            for (int k = 0; k < S_KSIZE; k++) {
#pragma HLS PIPELINE II=1
                dst[o][i][k] = src[n++];
            }
}

void snn_top(const input_t x[6 * S_L0],
             const weight_t w1[S_C1 * S_C0 * S_KSIZE], const acc_t b1[S_C1], int shift1, int th1,
             const weight_t w2[S_C2 * S_C1 * S_KSIZE], const acc_t b2[S_C2], int shift2, int th2,
             const weight_t w3[S_C3 * S_C2 * S_KSIZE], const acc_t b3[S_C3], int shift3, int th3,
             const weight_t wfc[S_N_CLASS * S_N_DENSE], const acc_t bfc[S_N_CLASS],
             acc_t scores[S_N_CLASS], int *pred, int spikes[4]) {
// everything is reached by the PS over one AXI-Lite port
#pragma HLS INTERFACE s_axilite port=x
#pragma HLS INTERFACE s_axilite port=w1
#pragma HLS INTERFACE s_axilite port=b1
#pragma HLS INTERFACE s_axilite port=shift1
#pragma HLS INTERFACE s_axilite port=th1
#pragma HLS INTERFACE s_axilite port=w2
#pragma HLS INTERFACE s_axilite port=b2
#pragma HLS INTERFACE s_axilite port=shift2
#pragma HLS INTERFACE s_axilite port=th2
#pragma HLS INTERFACE s_axilite port=w3
#pragma HLS INTERFACE s_axilite port=b3
#pragma HLS INTERFACE s_axilite port=shift3
#pragma HLS INTERFACE s_axilite port=th3
#pragma HLS INTERFACE s_axilite port=wfc
#pragma HLS INTERFACE s_axilite port=bfc
#pragma HLS INTERFACE s_axilite port=scores
#pragma HLS INTERFACE s_axilite port=pred
#pragma HLS INTERFACE s_axilite port=spikes
#pragma HLS INTERFACE s_axilite port=return

    count_t a0[S_C0][S_L0];
    count_t a1[S_C1][S_L1];
    count_t a2[S_C2][S_L2];
    count_t a3[S_C3][S_L3];
// 8 banks along time: the 7 neighbouring samples can be read together
#pragma HLS ARRAY_PARTITION variable=a0 type=cyclic factor=PAR_IN dim=1
#pragma HLS ARRAY_PARTITION variable=a0 type=cyclic factor=8 dim=2
#pragma HLS ARRAY_PARTITION variable=a1 type=cyclic factor=PAR_IN dim=1
#pragma HLS ARRAY_PARTITION variable=a1 type=cyclic factor=8 dim=2
#pragma HLS ARRAY_PARTITION variable=a2 type=cyclic factor=PAR_IN dim=1
#pragma HLS ARRAY_PARTITION variable=a2 type=cyclic factor=8 dim=2

    weight_t lw1[S_C1][S_C0][S_KSIZE];
    weight_t lw2[S_C2][S_C1][S_KSIZE];
    weight_t lw3[S_C3][S_C2][S_KSIZE];
#pragma HLS ARRAY_PARTITION variable=lw1 type=complete dim=3
#pragma HLS ARRAY_PARTITION variable=lw1 type=cyclic factor=PAR_IN dim=2
#pragma HLS ARRAY_PARTITION variable=lw2 type=complete dim=3
#pragma HLS ARRAY_PARTITION variable=lw2 type=cyclic factor=PAR_IN dim=2
#pragma HLS ARRAY_PARTITION variable=lw3 type=complete dim=3
#pragma HLS ARRAY_PARTITION variable=lw3 type=cyclic factor=PAR_IN dim=2

    copy_weights<S_C0, S_C1>(w1, lw1);
    copy_weights<S_C1, S_C2>(w2, lw2);
    copy_weights<S_C2, S_C3>(w3, lw3);

    int n0, n1, n2, n3;
    encode(x, a0, n0);
    conv_lif_pool<S_C0, S_C1, S_L0>(a0, lw1, b1, shift1, th1, a1, n1);
    conv_lif_pool<S_C1, S_C2, S_L1>(a1, lw2, b2, shift2, th2, a2, n2);
    conv_lif_pool<S_C2, S_C3, S_L2>(a2, lw3, b3, shift3, th3, a3, n3);
    dense(a3, wfc, bfc, scores, pred);
    spikes[0] = n0;
    spikes[1] = n1;
    spikes[2] = n2;
    spikes[3] = n3;
}
