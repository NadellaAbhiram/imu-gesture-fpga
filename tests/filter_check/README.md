# Filter check: board against Python

Runs the preprocessing (raw, FIR, IIR) on 8 test recordings, on the board and in Python, and checks that the
filtered samples and the int8 network input are identical (24 cases).

## Check the saved board output (no board needed)

Needs Python with NumPy and SciPy. In this folder:

    python board_filter_test.py board_log.txt

The last line should be `PASS: board and Python agree on all 24`.

## Run it on the board again

1. In Vitis, create a platform from `../../prebuilt/cnn/cnn.xsa` (standalone, `ps7_cortexa9_0`).
2. Create an application from the Hello World template and delete `helloworld.c`.
3. Add `filter_test_main.c`, `filter_test_data.h` and `../../firmware/common/preprocess.h` to its sources.
4. Build and run. Open a terminal at 921600 baud and save all the output to a text file, for example `my_log.txt`.
5. `python board_filter_test.py my_log.txt`

The program only uses the ARM core and the UART.

## Files

| File | What it is |
|---|---|
| `filter_test_main.c` | board program |
| `filter_test_data.h` | the test recordings (raw sensor counts) |
| `board_filter_test.py` | computes the same results in Python and compares |
| `gesture_data.py` | the Python preprocessing and filter coefficients |
| `board_log.txt` | output saved from the board |
