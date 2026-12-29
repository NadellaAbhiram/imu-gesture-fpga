# Fault tests on the board (DFX design)

`robust_main.c` runs on the ARM core. For the SNN and the CNN it resets the region during a run, starts a second time while
busy, reads the result too early and swaps during a run. After each fault it compares every score with the Python integer
model on 50 stored drawings (IIR). These are the fault tests of Table 18 in the report.

`board_log.txt` is the output saved from the board. That run used the first set of weights. The test data here
(`tv_iir.h`, `snn_tv_iir.h`) belongs to the final weights in `firmware/`, so the program can be built from this repository.

To run it, follow README step 5 for `dfx` in the main folder, but use `robust_main.c`, `tv_iir.h` and `snn_tv_iir.h` from
this folder instead of `dfx_live_main.c`. It prints over UART at 921600 baud and ends with `RB,summary,fails=0`.
