// 16-bit integer 1-D CNN for gesture recognition (PYNQ-Z2).
// conv16-pool4 -> conv32-pool4 -> conv32-pool4 -> dense 5
#ifndef CNN_H
#define CNN_H

#include <ap_int.h>
#include "data/cnn_dims.h"

typedef ap_int<8>  input_t;     // preprocessed sample from the PS
typedef ap_int<16> data_t;      // activations
typedef ap_int<16> weight_t;
typedef ap_int<48> acc_t;       // accumulator and bias (33 bits are needed)

// Array layouts (same as python/export_hls_cnn.py):
//   x   [channel][time]       channels ax ay az gx gy gz
//   w1..w3 [out][in][k]
//   wfc [class][channel][time]
// The weights are arguments so that one bitstream serves the raw, FIR and IIR filters.
void cnn_top(const input_t x[C0 * L0],
             const weight_t w1[C1 * C0 * KSIZE], const acc_t b1[C1], int shift1,
             const weight_t w2[C2 * C1 * KSIZE], const acc_t b2[C2], int shift2,
             const weight_t w3[C3 * C2 * KSIZE], const acc_t b3[C3], int shift3,
             const weight_t wfc[N_CLASS * N_DENSE], const acc_t bfc[N_CLASS],
             acc_t scores[N_CLASS], int *pred);

#endif
