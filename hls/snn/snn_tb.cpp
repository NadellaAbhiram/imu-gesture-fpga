// Testbench: every score and spike count from snn_top must equal the Python integer reference.
//   snn_tb        all recordings, all three filters
//   snn_tb 2      only the first 2 of each filter (for the slow RTL co-simulation)
// Returns 0 only if there is no mismatch.
#include <cstdio>
#include <cstdlib>
#include "snn.h"
#include "data/snn_weights_raw.h"
#include "data/snn_weights_fir.h"
#include "data/snn_weights_iir.h"
#include "data/snn_tv_raw.h"
#include "data/snn_tv_fir.h"
#include "data/snn_tv_iir.h"

template <class T, class S>
static void copy(T *dst, const S *src, int n) {
    for (int i = 0; i < n; i++)
        dst[i] = src[i];
}

struct Net {
    weight_t w1[S_C1 * S_C0 * S_KSIZE], w2[S_C2 * S_C1 * S_KSIZE], w3[S_C3 * S_C2 * S_KSIZE];
    weight_t wfc[S_N_CLASS * S_N_DENSE];
    acc_t b1[S_C1], b2[S_C2], b3[S_C3], bfc[S_N_CLASS];
    int shift1, shift2, shift3, th1, th2, th3;
};

#define LOAD(net, F)                                                                          \
    do {                                                                                      \
        copy(net.w1, SW1_##F, S_C1 * S_C0 * S_KSIZE);  copy(net.b1, SB1_##F, S_C1);           \
        copy(net.w2, SW2_##F, S_C2 * S_C1 * S_KSIZE);  copy(net.b2, SB2_##F, S_C2);           \
        copy(net.w3, SW3_##F, S_C3 * S_C2 * S_KSIZE);  copy(net.b3, SB3_##F, S_C3);           \
        copy(net.wfc, SWFC_##F, S_N_CLASS * S_N_DENSE);  copy(net.bfc, SBFC_##F, S_N_CLASS);  \
        net.shift1 = S_SHIFT1_##F;  net.shift2 = S_SHIFT2_##F;  net.shift3 = S_SHIFT3_##F;    \
        net.th1 = S_TH1_##F;  net.th2 = S_TH2_##F;  net.th3 = S_TH3_##F;                      \
    } while (0)

static int run(const char *name, const Net &net, int n_test, const signed char *tv_x,
               const long long *tv_scores, const int *tv_count, const signed char *tv_label) {
    int mismatches = 0, correct = 0;
    for (int n = 0; n < n_test; n++) {
        input_t x[6 * S_L0];
        copy(x, tv_x + n * 6 * S_L0, 6 * S_L0);

        acc_t scores[S_N_CLASS];
        int pred, spikes[4];
        snn_top(x, net.w1, net.b1, net.shift1, net.th1, net.w2, net.b2, net.shift2, net.th2,
                net.w3, net.b3, net.shift3, net.th3, net.wfc, net.bfc, scores, &pred, spikes);

        int best = 0;
        bool same = true;
        for (int c = 0; c < S_N_CLASS; c++) {
            if (scores[c] != acc_t(tv_scores[n * S_N_CLASS + c]))
                same = false;
            if (tv_scores[n * S_N_CLASS + c] > tv_scores[n * S_N_CLASS + best])
                best = c;
        }
        for (int l = 0; l < 4; l++)
            if (spikes[l] != tv_count[n * 4 + l])
                same = false;
        if (!same || pred != best) {
            mismatches++;
            if (mismatches <= 3)
                printf("  %s test %d differs (got class %d, expected %d; spikes %d %d %d %d, expected %d %d %d %d)\n",
                       name, n, pred, best, spikes[0], spikes[1], spikes[2], spikes[3],
                       tv_count[n * 4], tv_count[n * 4 + 1], tv_count[n * 4 + 2], tv_count[n * 4 + 3]);
        }
        correct += (pred == tv_label[n]);
    }
    printf("%s: %d tests, %d mismatches, %d correct\n", name, n_test, mismatches, correct);
    return mismatches;
}

#define RUN(F)                                                                            \
    do {                                                                                  \
        static Net net;                                                                   \
        LOAD(net, F);                                                                     \
        int n = (limit > 0 && limit < S_N_TEST_##F) ? limit : S_N_TEST_##F;               \
        bad += run(#F, net, n, STV_X_##F, STV_SCORES_##F, STV_COUNT_##F, STV_LABEL_##F);  \
    } while (0)

int main(int argc, char **argv) {
    int limit = (argc > 1) ? atoi(argv[1]) : 0;
    int bad = 0;
    RUN(raw);
    RUN(fir);
    RUN(iir);
    printf(bad ? "FAIL\n" : "PASS\n");
    return bad ? 1 : 0;
}
