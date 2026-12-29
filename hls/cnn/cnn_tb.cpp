// Testbench: every score from cnn_top must equal the Python integer reference.
//   cnn_tb        all recordings, all three filters
//   cnn_tb 2      only the first 2 of each filter (for the slow RTL co-simulation)
// Returns 0 only if there is no mismatch.
#include <cstdio>
#include <cstdlib>
#include "cnn.h"
#include "data/weights_raw.h"
#include "data/weights_fir.h"
#include "data/weights_iir.h"
#include "data/tv_raw.h"
#include "data/tv_fir.h"
#include "data/tv_iir.h"

template <class T, class S>
static void copy(T *dst, const S *src, int n) {
    for (int i = 0; i < n; i++)
        dst[i] = src[i];
}

struct Net {
    weight_t w1[C1 * C0 * KSIZE], w2[C2 * C1 * KSIZE], w3[C3 * C2 * KSIZE], wfc[N_CLASS * N_DENSE];
    acc_t b1[C1], b2[C2], b3[C3], bfc[N_CLASS];
    int shift1, shift2, shift3;
};

#define LOAD(net, F)                                                              \
    do {                                                                          \
        copy(net.w1, W1_##F, C1 * C0 * KSIZE);  copy(net.b1, B1_##F, C1);         \
        copy(net.w2, W2_##F, C2 * C1 * KSIZE);  copy(net.b2, B2_##F, C2);         \
        copy(net.w3, W3_##F, C3 * C2 * KSIZE);  copy(net.b3, B3_##F, C3);         \
        copy(net.wfc, WFC_##F, N_CLASS * N_DENSE);  copy(net.bfc, BFC_##F, N_CLASS); \
        net.shift1 = SHIFT1_##F;  net.shift2 = SHIFT2_##F;  net.shift3 = SHIFT3_##F; \
    } while (0)

static int run(const char *name, const Net &net, int n_test, const signed char *tv_x,
               const long long *tv_scores, const signed char *tv_label) {
    int mismatches = 0, correct = 0;
    for (int n = 0; n < n_test; n++) {
        input_t x[C0 * L0];
        copy(x, tv_x + n * C0 * L0, C0 * L0);

        acc_t scores[N_CLASS];
        int pred;
        cnn_top(x, net.w1, net.b1, net.shift1, net.w2, net.b2, net.shift2,
                net.w3, net.b3, net.shift3, net.wfc, net.bfc, scores, &pred);

        int best = 0;
        bool same = true;
        for (int c = 0; c < N_CLASS; c++) {
            if (scores[c] != acc_t(tv_scores[n * N_CLASS + c]))
                same = false;
            if (tv_scores[n * N_CLASS + c] > tv_scores[n * N_CLASS + best])
                best = c;
        }
        if (!same || pred != best) {
            mismatches++;
            if (mismatches <= 3)
                printf("  %s test %d differs (got class %d, expected %d)\n", name, n, pred, best);
        }
        correct += (pred == tv_label[n]);
    }
    printf("%s: %d tests, %d mismatches, %d correct\n", name, n_test, mismatches, correct);
    return mismatches;
}

#define RUN(F)                                                                    \
    do {                                                                          \
        static Net net;                                                           \
        LOAD(net, F);                                                             \
        int n = (limit > 0 && limit < N_TEST_##F) ? limit : N_TEST_##F;           \
        bad += run(#F, net, n, TV_X_##F, TV_SCORES_##F, TV_LABEL_##F);            \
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
