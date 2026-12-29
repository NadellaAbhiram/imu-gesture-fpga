# Hand-gesture recognition on an FPGA: CNN and SNN

A hand-held IMU (LSM6DSO32) is read by a PYNQ-Z2 (Zynq xc7z020). The ARM core keeps the signal raw or
filters it (FIR or IIR), and a CNN or a spiking CNN (SNN) in the FPGA recognises what was drawn:
idle, circle, square, triangle or stroke.

| Design | What runs in the FPGA |
|---|---|
| `cnn` | the CNN only |
| `snn` | the SNN only |
| `dfx` | one region shared by both, swapped while the program runs (DFX) |

## Folders

| Folder | Content |
|---|---|
| `prebuilt/` | Bitstream, hardware export (`.xsa`), program (`.elf`) and `ps7_init.tcl` for each design |
| `hardware/` | VHDL of the IMU recorder and constraints |
| `hls/` | HLS source of the two networks, and the packaged IP the Vivado projects use |
| `vivado/` | One Vivado project per design |
| `firmware/` | C source of the programs on the ARM core |
| `pc/` | Viewer on the computer |
| `training/` | Recordings, training and export code, trained weights |
| `tools/` | Turns the DFX partial bitstreams into C headers |
| `reports/` | Vivado and HLS reports: synthesis, implementation, DRC, timing, power, simulation |
| `analysis/` | Scripts that make the comparison tables: six configurations, filters, robustness, SNN encoding |
| `results/` | Output of those scripts and the board test on 50 new drawings |
| `tests/` | Filter check (board against Python; `board_log.txt` is the report's `board_filter_test_log.txt`) and fault tests on the board |

## You need

- PYNQ-Z2 and a micro-USB cable
- LSM6DSO32 IMU on SPI: CS = W14, MISO = Y14, MOSI = T11, SCLK = T10
- AMD Vivado and Vitis 2026.1 (other versions are not tested)
- Python 3 (training and analysis also need PyTorch, NumPy, SciPy and Matplotlib)

## Quick start: run the live board

1. Connect the IMU and the board, and power the board.
2. Load the DFX design:

       cd prebuilt
       xsdb run_on_board.tcl dfx

3. Start the viewer (use your own COM port):

       cd pc
       pip install -r requirements.txt
       python board_view.py --port COM7

4. Press `s`, draw a shape on the table, press `s` again. The answers of both networks for raw, FIR and IIR
   appear. The serial speed is 921600 baud.

`prebuilt/dfx` holds the program with the final weights. **The programs in `prebuilt/cnn` and `prebuilt/snn`
were built with an earlier set of weights**; build them again (step 5) to get the final ones.

## Build everything from scratch

Each step uses the result of the one before. To change only the weights, do steps 2 and 5.

### 1. Train the networks (optional, the trained weights are included)

    cd training/python
    python train_final.py --tag final --model cnn  --filter raw
    python train_final.py --tag final --model cnn  --filter fir
    python train_final.py --tag final --model cnn  --filter iir
    python train_final.py --tag final --model csnn --filter raw
    python train_final.py --tag final --model csnn --filter fir
    python train_final.py --tag final --model csnn --filter iir

This overwrites the included weights in `training/results/final/`. A new run gives slightly different weights.

### 2. Export the weights to C headers

    cd training/python
    python export_hls_cnn.py
    python export_hls_snn.py

Copy the results into the firmware:

- `training/hls/cnn/data/weights_*.h`, `cnn_dims.h` to `firmware/cnn/`
- `training/hls/snn/data/snn_weights_*.h`, `snn_dims.h` to `firmware/snn/`

With the included weights, these files are identical to the ones already in `firmware/`.

### 3. HLS (only if you change the network code)

In `hls/cnn`:

    v++ -c --mode hls --config hls_par2.cfg --work_dir work
    vitis-run --mode hls --package --config hls_par2.cfg --work_dir work

In `hls/snn` the same with `hls_par4.cfg`. Unpack the `.zip` that appears in `work/` into `ip/`.

To simulate against the test vectors in `data/` (made by step 2, all 114 validation recordings per filter):

    vitis-run --mode hls --csim --config hls_par2.cfg --work_dir work
    vitis-run --mode hls --cosim --config hls_par2.cfg --work_dir work

### 4. Vivado

Open the `.xpr` in `vivado/<design>/project/`, then **Generate Bitstream**, then **File > Export > Export
Hardware** (include the bitstream). For `dfx`, both configurations are built and each gives a partial bitstream.

### 5. Vitis

1. Create a platform from the `.xsa` (standalone, `ps7_cortexa9_0`).
2. Create an application from the Hello World template and delete `helloworld.c`.
3. Copy in the sources:
   - `cnn`: `firmware/cnn/` and `firmware/common/`
   - `snn`: `firmware/snn/` and `firmware/common/`
   - `dfx`: `firmware/dfx/`, `firmware/common/` and the `.h` files of `firmware/cnn/` and `firmware/snn/`.
     Add `xcnn_top.c` to the sources in `UserConfig.cmake`.
4. Build. To load it with `run_on_board.tcl`, copy the `.elf`, `.bit` and `ps7_init.tcl` into
   `prebuilt/<design>/` under the same names.

### 6. DFX only: new partial bitstreams

The DFX program carries both partial bitstreams. They fit only the static design they were built with, so after
every change to the DFX hardware run, from the repository root, and then build the program again:

    vivado -mode batch -source tools/make_dfx_bins.tcl
    python tools/make_dfx_headers.py

## Reproduce the comparison

    python analysis/evaluate_six.py
    python analysis/filter_analysis.py
    python analysis/robustness_tests.py
    python analysis/snn_tradeoff.py

See `analysis/README.md` for what each one makes.

## Recording your own drawings

Build `firmware/record/record_main.c` like the other programs (step 5) and load it, then run
`python record_app.py --port COM7` in `training/python`. The CSV files go to `training/data/raw/`.

## Data

| Folder in `training/data/` | Recordings | Use |
|---|---|---|
| `dataset_ext/train` | 1,065 | training |
| `dataset_ext/val` | 114 | choosing the epoch |
| `live/test_20261222` | 50 | test of the final weights on the board |
| `held_back/classmate1`, `classmate2` | 30 + 150 | not used in training |

One CSV per drawing, six channels of raw 16-bit sensor counts at 104 Hz. Other people's recordings are
labelled only as `classmate1`, `classmate2` (and friends' drawings share the author's prefix).

Board results with the final weights, 50 new drawings, correct with raw / FIR / IIR:
CNN 49 / 48 / 49, SNN 46 / 48 / 47.
