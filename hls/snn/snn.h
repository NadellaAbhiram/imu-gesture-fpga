// Spiking 1-D CNN for gesture recognition (PYNQ-Z2).
// spike encoder -> (conv -> leaky integrate-and-fire -> spike count over 4 steps) x 3 -> dense 5
#ifndef SNN_H
#define SNN_H

#include <ap_int.h>
#include "data/snn_dims.h"

typedef ap_int<8>  input_t;     // preprocessed sample from the PS (same as the CNN's input)
typedef ap_uint<3> count_t;     // spikes: 0/1 at the input, 0..4 after pooling
typedef ap_int<16> weight_t;
typedef ap_int<16> mem_t;       // membrane potential
typedef ap_int<32> acc_t;       // accumulator and bias (22 bits are needed)

#define MEM_MAX 32767
#define MEM_MIN (-32768)

// Array layouts (same as python/export_hls_snn.py):
//   x   [channel][time]       channels ax ay az gx gy gz
//   w1..w3 [out][in][k]
//   wfc [class][channel][time]
//   spikes: number of spikes at the input and after each of the three layers (spike activity)
// The weights are arguments so that one bitstream serves the raw, FIR and IIR filters.
void snn_top(const input_t x[6 * S_L0],
             const weight_t w1[S_C1 * S_C0 * S_KSIZE], const acc_t b1[S_C1], int shift1, int th1,
             const weight_t w2[S_C2 * S_C1 * S_KSIZE], const acc_t b2[S_C2], int shift2, int th2,
             const weight_t w3[S_C3 * S_C2 * S_KSIZE], const acc_t b3[S_C3], int shift3, int th3,
             const weight_t wfc[S_N_CLASS * S_N_DENSE], const acc_t bfc[S_N_CLASS],
             acc_t scores[S_N_CLASS], int *pred, int spikes[4]);

#endif
