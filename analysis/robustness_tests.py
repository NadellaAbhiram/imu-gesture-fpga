r"""
robustness_tests.py - what happens to the six configurations when the sample stream is damaged.

Takes the 50 live recordings (training\data\live\test_20261222, read only), damages the raw samples the way a real link or sensor could, and
runs the recordings through the same preprocessing and the float versions of the networks that are on the board
(training\results\final; the integer versions give the same answers on these data). Reports accuracy per damage and shows
that nothing crashes (a recording of any length from 8 samples, any values).

  python robustness_tests.py            writes results\robustness\summary.md  (about 10 minutes)
"""
import os
import sys
import time
import numpy as np

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "training", "python"))
import gesture_data as gd
import torch
from models import MODELS

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "results", "robustness")
os.makedirs(OUT, exist_ok=True)
REPS = 2
KEYS = [(m, f) for m in ("cnn", "csnn") for f in gd.FILTERS]
rng = np.random.default_rng(7)


def drop(v, frac):                               # lost samples: the stream is shorter, later samples shift earlier
    keep = rng.random(len(v)) >= frac
    keep[:8] = True
    return v[keep]

def repeat(v, frac):                             # repeated samples (the 3 % sensor beat, or a stuck read)
    idx = np.arange(len(v)); dup = rng.random(len(v)) < frac
    return v[np.sort(np.concatenate([idx, idx[dup]]))]

def gap(v, length):                              # one lost block in the middle (e.g. a UART burst)
    s = len(v) // 2
    return np.concatenate([v[:s], v[s + length:]])

def spikes(v, frac, value):                      # malformed values: single samples replaced by an extreme or garbage
    w = v.copy()
    hit = rng.random(len(v)) < frac; hit[:8] = False
    if value == "garbage":
        w[hit] = rng.integers(-32768, 32768, (hit.sum(), 6))
    else:
        w[hit] = value
    return w

def noise(v, mult):                              # extra sensor noise, multiples of the idle noise (about 8 counts accel, 3 gyro)
    s = np.array([8, 8, 8, 3, 3, 3]) * mult
    return v + np.round(rng.normal(0, 1, v.shape) * s).astype(np.int64)

def clip16(v):
    return np.clip(v, -32768, 32767)

TESTS = [
    ("none (reference)", lambda v: v),
    ("1 % of samples lost", lambda v: drop(v, 0.01)),
    ("5 % of samples lost", lambda v: drop(v, 0.05)),
    ("20 % of samples lost", lambda v: drop(v, 0.20)),
    ("one block of 10 samples lost (0.1 s)", lambda v: gap(v, 10)),
    ("one block of 30 samples lost (0.3 s)", lambda v: gap(v, 30)),
    ("3 % of samples repeated", lambda v: repeat(v, 0.03)),
    ("20 % of samples repeated", lambda v: repeat(v, 0.20)),
    ("1 % of samples = sensor limit (+32767)", lambda v: spikes(v, 0.01, 32767)),
    ("1 % of samples = zero row", lambda v: spikes(v, 0.01, 0)),
    ("1 % of samples = random garbage", lambda v: spikes(v, 0.01, "garbage")),
    ("5 % of samples = random garbage", lambda v: spikes(v, 0.05, "garbage")),
    ("noise 3x idle", lambda v: clip16(noise(v, 3))),
    ("noise 10x idle", lambda v: clip16(noise(v, 10))),
    ("recording cut after 60 %", lambda v: v[: max(int(len(v) * 0.6), 8)]),
    ("recording cut after 40 %", lambda v: v[: max(int(len(v) * 0.4), 8)]),
    ("1 s of rest added in front", lambda v: np.concatenate([np.repeat(v[:8].mean(0, keepdims=True), 104, 0).astype(np.int64), v])),
]

def load_nets():
    nets = {}
    for m, f in KEYS:
        nets[m, f] = MODELS[m](t=gd.T)
        nets[m, f].load_state_dict(torch.load(os.path.join(ROOT, "training", "results", "final", "%s_%s_final_s1.pt" % (m, f)),
                                              map_location="cpu"))
        nets[m, f].eval()
    return nets


def classify(nets, v):                           # raw counts [n, 6] -> {(model, filter): probability per class}
    out = {}
    for f in gd.FILTERS:
        x = gd.preprocess(np.asarray(v, dtype=np.int64), f)
        w = gd.window(x, gd.onset(x))[None]
        for m in ("cnn", "csnn"):
            inp = gd.to_int8(w).astype(np.float32) / 128.0 if m == "cnn" else gd.spike_encode(w).astype(np.float32)
            with torch.no_grad():
                out[m, f] = torch.softmax(nets[m, f](torch.from_numpy(inp))[0], 0).numpy()
    return out


nets = load_nets()
data = gd.load([os.path.join(ROOT, "training", "data", "live", "test_20261222")])
print(len(data), "live recordings")
lines = ["# Robustness: accuracy on the 50 live drawings of 2026-12-22 when the sample stream is damaged\n",
         "Same preprocessing as the board; float versions of the board networks; %d random repetitions per damage.\n" % REPS,
         "| damage | " + " | ".join("%s %s" % ("CNN" if m == "cnn" else "SNN", f) for m, f in KEYS) + " |",
         "|---|" + "---|" * len(KEYS)]
t0 = time.time()
for name, fn in TESTS:
    ok = {k: 0 for k in KEYS}; n = 0
    for rep in range(1 if name.startswith("none") else REPS):
        for rn, cls, v in data:
            res = classify(nets, fn(v.astype(np.int64)))
            n += 1
            for k in KEYS:
                ok[k] += int(np.argmax(res[k])) == cls
    row = "| %s | %s |" % (name, " | ".join("%.0f %%" % (100 * ok[k] / n) for k in KEYS))
    print(row, "(%.0f s)" % (time.time() - t0), flush=True)
    lines.append(row)

# no crash on extreme lengths and values
lines += ["", "## Extremes (no crash, an answer is always produced)\n"]
for name, v in [("8 samples (shortest the board accepts)", rng.integers(-300, 300, (8, 6))),
                ("540 samples (longest buffer)", rng.integers(-2000, 2000, (540, 6))),
                ("all zeros, 300 samples", np.zeros((300, 6), int)),
                ("all sensor limit +32767, 300 samples", np.full((300, 6), 32767)),
                ("alternating +32767 / -32768, 300 samples", np.tile(np.array([[32767] * 6, [-32768] * 6]), (150, 1)))]:
    try:
        res = classify(nets, v.astype(np.int64))
        ans = ", ".join("%s %s" % ("CNN" if m == "cnn" else "SNN", gd.CLASSES[int(np.argmax(res[m, "iir"]))]) for m in ("cnn", "csnn"))
        lines.append("- %s: answers (IIR) %s" % (name, ans))
    except Exception as e:                                       # a crash is a result too
        lines.append("- %s: FAILED %r" % (name, e))
open(os.path.join(OUT, "summary.md"), "w").write("\n".join(lines) + "\n")
print("\n".join(lines[-8:]))
