"""Loading, preprocessing, augmentation and spike encoding for the gesture recordings.

Everything in preprocess() / to_int8() / delta_encode() uses integer steps that the FPGA
(or the PS C code) can repeat exactly. augment() is for training only.
"""
import glob
import os
import re

import numpy as np
from scipy import signal

FS = 104
T = 416                       # window: 4 s
PRE = 16                      # samples kept before the detected start of motion
CLASSES = ["idle", "circle", "square", "triangle", "stroke"]   # same order as the firmware
CUTOFF_HZ = 10.0
FILTERS = ["raw", "fir", "iir"]

# fixed-point filter coefficients (print_coefficients() gives the values for HLS / C)
FIR_Q = 15
FIR_B = np.round(signal.firwin(31, CUTOFF_HZ, fs=FS) * (1 << FIR_Q)).astype(np.int64)
IIR_Q = 14
_b, _a = signal.butter(2, CUTOFF_HZ, fs=FS)
IIR_B = np.round(_b * (1 << IIR_Q)).astype(np.int64)
IIR_A = np.round(_a * (1 << IIR_Q)).astype(np.int64)
IIR_FRAC = 8                  # extra fraction bits kept in the IIR output state

# channel order: ax ay az gx gy gz
SHIFT = np.array([7, 7, 6, 5, 5, 8])                        # int8 = counts >> SHIFT (saturated)
SIGMA_STEP = 32                                             # spike encoder step, int8 units
THETA = np.array([410, 410, 410, 343, 343, 1143])           # delta-encoder step, raw counts
ONSET_ACC = 246               # 0.03 g
ONSET_GZ = 571                # 5 deg/s


def load(data_dirs):
    """Return a list of (name, class index, int array [n, 6]). Files marked _BAD are skipped."""
    out = []
    for d in data_dirs:
        for f in sorted(glob.glob(os.path.join(d, "*.csv"))):
            m = re.match(r"(.+)_s(\d+)_([a-z]+)_(\d+)\.csv$", os.path.basename(f))
            if not m or m.group(3) not in CLASSES:
                continue
            with open(f) as fh:
                rows = [l.split(",") for l in fh.read().splitlines() if l[:1].isdigit()]
            v = np.array(rows, dtype=np.int64)[:, 2:8]
            out.append((os.path.basename(f), CLASSES.index(m.group(3)), v))
    return out


def fir(x):
    y = np.empty_like(x)
    for c in range(x.shape[1]):
        acc = np.convolve(x[:, c], FIR_B)[: len(x)]          # sum all products first ...
        y[:, c] = (acc + (1 << (FIR_Q - 1))) >> FIR_Q        # ... then round and shift once
    return y


def iir(x):
    y = np.empty_like(x)
    b0, b1, b2 = (int(v) for v in IIR_B)
    a1, a2 = int(IIR_A[1]), int(IIR_A[2])
    for c in range(x.shape[1]):
        x1 = x2 = y1 = y2 = 0
        for n, x0 in enumerate((x[:, c] << IIR_FRAC).tolist()):
            y0 = (b0 * x0 + b1 * x1 + b2 * x2 - a1 * y1 - a2 * y2 + (1 << (IIR_Q - 1))) >> IIR_Q
            y[n, c] = (y0 + (1 << (IIR_FRAC - 1))) >> IIR_FRAC
            x2, x1, y2, y1 = x1, x0, y1, y0
    return y


def preprocess(v, filt):
    """Remove the rest offset (mean of the first 8 samples, board still), then filter."""
    x = v - ((v[:8].sum(0) + 4) >> 3)
    if filt == "fir":
        x = fir(x)
    elif filt == "iir":
        x = iir(x)
    return x


def onset(x):
    """First sample where 4 of the last 7 samples show motion (0 if the board never moves)."""
    moving = (np.abs(x[:, 0]) + np.abs(x[:, 1]) > ONSET_ACC) | (np.abs(x[:, 5]) > ONSET_GZ)
    count = np.convolve(moving.astype(int), np.ones(7, int))[: len(x)]
    hit = np.nonzero(count >= 4)[0]
    return max(int(hit[0]) - 6, 0) if len(hit) else 0


def window(x, start):
    """T samples from start - PRE, zero padded (zero = board at rest)."""
    s = max(start - PRE, 0)
    w = np.zeros((T, 6), dtype=np.int64)
    part = x[s: s + T]
    w[: len(part)] = part
    return w


def motion(a):
    """(first, last) sample of the movement, or None if the board never moves."""
    m = (np.hypot(a[:, 0], a[:, 1]) > ONSET_ACC) | (np.abs(a[:, 5]) > ONSET_GZ)
    i = np.nonzero(np.convolve(m.astype(int), np.ones(7, int), "same") >= 4)[0]
    return (max(int(i[0]) - 8, 0), min(int(i[-1]) + 12, len(a))) if len(i) else None


def augment(x, rng):
    """Training only: new direction, mirror, size and speed. x = preprocessed [n, 6].

    Drawing the same shape s times faster scales acceleration by s^2 and gyro rate by s.
    """
    start = onset(x)
    a = x.astype(np.float64)
    seg = motion(a)
    lo = 0.65
    if seg is not None:                               # a slowed copy must still fit the window
        lo = min(max(lo, (seg[1] - seg[0]) / (T - PRE)), 1.0)
    speed = float(np.exp(rng.uniform(np.log(lo), np.log(1.6))))
    th = rng.uniform(0, 2 * np.pi)
    r = np.array([[np.cos(th), -np.sin(th)], [np.sin(th), np.cos(th)]])
    a[:, 0:2] = a[:, 0:2] @ r.T                       # in-plane acceleration
    a[:, 3:5] = a[:, 3:5] @ r.T                       # gx, gy turn with it
    if rng.random() < 0.5:                            # mirror: clockwise <-> counter-clockwise
        a[:, [1, 3, 5]] *= -1
    pos = np.arange(0, len(a) - 1, speed)
    a = np.stack([np.interp(pos, np.arange(len(a)), a[:, c]) for c in range(6)], 1)
    a[:, 0:3] *= speed ** 2
    a[:, 3:6] *= speed
    a *= rng.uniform(0.75, 1.3)                       # size / pressure
    a += rng.normal(0, 12, a.shape)
    a = np.round(a).astype(np.int64)
    return window(a, int(start / speed) + int(rng.integers(-10, 11)))


def to_int8(w):
    """[..., T, 6] counts -> int8 range, rounding."""
    return np.clip((w + (1 << (SHIFT - 1))) >> SHIFT, -128, 127).astype(np.int8)


def delta_encode(w):
    """[N, T, 6] counts -> [N, T, 12] spikes (6 up, then 6 down), one reference level per channel."""
    ref = np.zeros((w.shape[0], 6), dtype=np.int64)
    s = np.zeros((w.shape[0], w.shape[1], 12), dtype=np.uint8)
    for t in range(w.shape[1]):
        up = w[:, t] - ref >= THETA
        dn = ref - w[:, t] >= THETA
        ref += THETA * up - THETA * dn
        s[:, t, :6] = up
        s[:, t, 6:] = dn
    return s


def spike_encode(w):
    """[N, T, 6] counts -> [N, T, 12] spikes (6 up, then 6 down). Sigma-delta: the spike rate follows the signal.

    Integer accumulator per channel: add the int8 value, spike and subtract the step when |acc| reaches it,
    accumulator limited to +-2 steps. (delta_encode above is the older encoder, kept for comparison.)
    """
    v = to_int8(w).astype(np.int32)
    acc = np.zeros((len(v), 6), np.int32)
    s = np.zeros((len(v), v.shape[1], 12), np.uint8)
    for t in range(v.shape[1]):
        acc = np.clip(acc + v[:, t], -2 * SIGMA_STEP, 2 * SIGMA_STEP)
        up, dn = acc >= SIGMA_STEP, acc <= -SIGMA_STEP
        acc += SIGMA_STEP * dn - SIGMA_STEP * up
        s[:, t, :6], s[:, t, 6:] = up, dn
    return s


def print_coefficients():
    print("FIR Q%d:" % FIR_Q, FIR_B.tolist())
    print("IIR Q%d: b=%s a=%s" % (IIR_Q, IIR_B.tolist(), IIR_A.tolist()))
    print("int8 shifts:", SHIFT.tolist(), " sigma-delta step:", SIGMA_STEP, " old delta steps:", THETA.tolist())


if __name__ == "__main__":
    print_coefficients()
