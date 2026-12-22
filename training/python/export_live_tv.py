"""Board test vectors from the 50 live drawings (held out: never used for training).

  python export_live_tv.py

Runs the two normal exporters, with the test recordings taken from data/live instead of the
validation set. Scales still come from the training data, so the weights are the same as usual.

Writes  hls/cnn/data_live/   and   hls/snn/data_live/    (same file names as data/)
The "val:" lines it prints are about the live drawings here.
"""
import os

import export_hls_cnn as cnn
import export_hls_snn as snn

SESSION = "test_20261222"
original_load = cnn.load


def live_load(part, filt):
    if part != "val":
        return original_load(part, filt)
    keep = cnn.DATA
    cnn.DATA = os.path.join(cnn.ROOT, "data", "live")
    try:
        return original_load(SESSION, filt)
    finally:
        cnn.DATA = keep


cnn.load = snn.load = live_load
cnn.OUT = os.path.join(cnn.ROOT, "hls", "cnn", "data_live")
snn.OUT = os.path.join(snn.ROOT, "hls", "snn", "data_live")
cnn.main()
snn.main()
