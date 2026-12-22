r"""
Compares the filters on the board (C on the ARM core) with Python.

  python board_filter_test.py board_log.txt

The test recordings are read from filter_test_data.h, the same file the board program is built with:
4 real recordings (idle, circle, square, stroke) and 4 edge cases (8 samples, 540 samples of noise,
saturation, step). Each one is run raw, FIR and IIR: 24 cases. For every case the filtered samples
(all 6 channels) and the int8 window for the network must be identical on both sides; they are
compared through a hash.
"""
import os
import re
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import gesture_data as gd

FILTERS = ["raw", "fir", "iir"]


def fnv(data):
    h = 0x811C9DC5
    for b in data:
        h = ((h ^ b) * 0x01000193) & 0xFFFFFFFF
    return h


def recordings():
    text = open(os.path.join(HERE, "filter_test_data.h")).read()
    out = []
    for n, body in re.findall(r"FT_REC\d+\[(\d+)\]\[6\] = \{.*?\n(.*?)\n\};", text, re.S):
        v = np.array(re.findall(r"-?\d+", body), dtype=np.int64).reshape(int(n), 6)
        out.append(v)
    return out


def reference(v, filt):
    """(start, hash of filtered samples, hash of int8 window) as the board code computes them"""
    x = gd.preprocess(v, filt)
    start = gd.onset(x)
    w = gd.window(x, start)
    q = np.clip((w + (1 << (gd.SHIFT - 1))) >> gd.SHIFT, -128, 127).astype(np.int8)
    return start, "%08x" % fnv(x.astype("<i4").tobytes()), "%08x" % fnv(q.T.astype(np.int8).tobytes())


def main(log):
    got = {}
    for line in open(log, errors="replace"):
        line = line.strip()
        if line.startswith("FT,"):
            p = dict(kv.split("=") for kv in line.split(",")[1:])
            got[(int(p["rec"]), p["filter"])] = p

    recs = recordings()
    bad = 0
    for r, v in enumerate(recs):
        for filt in FILTERS:
            start, hx, ho = reference(v, filt)
            g = got.get((r, filt))
            ok = g is not None and (int(g["n"]), int(g["start"]), g["hash_x"], g["hash_out"]) == (len(v), start, hx, ho)
            bad += not ok
            print("%-4s rec %d %-3s n=%d start=%d" % ("OK" if ok else "DIFF", r, filt, len(v), start))

    total = len(recs) * len(FILTERS)
    print("\nPASS: board and Python agree on all %d" % total if total and not bad else "\nFAIL: %d of %d differ" % (bad, total))
    return 1 if bad or not total else 0


if __name__ == "__main__":
    if len(sys.argv) != 2:
        print(__doc__)
        sys.exit(1)
    sys.exit(main(sys.argv[1]))
