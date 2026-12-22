"""HLS step 1 for the SNN: turn the trained SNNs into integers and write them as C headers.

  python export_hls_snn.py

Reads   results/final/csnn_<raw|fir|iir>_final_s1.pt, data/dataset_final (read only)
Writes  hls/snn/data/snn_dims.h             layer sizes (same for all three filters)
        hls/snn/data/snn_weights_<filter>.h weights, biases, shifts and thresholds
        hls/snn/data/snn_tv_<filter>.h      test inputs and the expected outputs

int_forward() below is the reference: the HLS C code must give exactly the same numbers.
The input is the same int8 window as the CNN's; encode() turns it into the 12 spike trains.

One neuron, one time step:
  I = (sum(w * spike_count) + bias + half) >> shift
  v = v - ((v + 8) >> 4) + I, limited to 16 bits           leak 1/16
  spike if v > threshold, then v -= threshold
The dense layer keeps the raw sums; the largest one is the answer.
"""
import os

import numpy as np
import torch
import torch.nn.functional as F

import gesture_data as gd
from export_hls_cnn import c_array, load
from models import ConvSNN

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.join(HERE, "..")
OUT = os.path.join(ROOT, "hls", "snn", "data")

QMAX = 32767                  # 16-bit weights and membrane
LEAK = 4                      # v loses 1/2^4 each step
KSIZE, PAD, POOL = 7, 3, 4
CH = [12, 24, 32, 32]


def fold(net):
    """[(weight, bias)] for the three convs with BatchNorm folded in, then the dense layer."""
    layers = []
    for conv, bn in zip(net.convs, net.norms):
        g = bn.weight.detach().double() / torch.sqrt(bn.running_var.double() + bn.eps)
        layers.append((conv.weight.detach().double() * g[:, None, None],
                       bn.bias.detach().double() - bn.running_mean.double() * g))
    layers.append((net.fc.weight.detach().double(), net.fc.bias.detach().double()))
    return layers


def encode(x8):
    """[6, T] int8 -> [12, T] spikes: 6 'up' rows, then 6 'down' rows (sigma-delta, step 32)."""
    step = gd.SIGMA_STEP
    acc = np.zeros(6, np.int64)
    s = np.zeros((12, x8.shape[1]), np.int64)
    for t in range(x8.shape[1]):
        acc = np.clip(acc + x8[:, t], -2 * step, 2 * step)
        up, dn = acc >= step, acc <= -step
        acc += step * dn - step * up
        s[:6, t], s[6:, t] = up, dn
    return s


def float_peaks(layers, x):
    """x: [N, 12, T] spikes. Largest |membrane| of each conv layer, in floating point."""
    peaks = []
    for w, b in layers[:3]:
        cur = F.conv1d(x, w, b, padding=PAD)
        v = torch.zeros_like(cur[:, :, 0])
        out, peak = [], 0.0
        for i_t in cur.unbind(2):
            v = (1 - 2.0 ** -LEAK) * v + i_t
            peak = max(peak, v.abs().max().item())
            s = (v > 1).double()
            v = v - s
            out.append(s)
        peaks.append(peak)
        x = F.avg_pool1d(torch.stack(out, 2), POOL)
    return peaks


def frac_bits(largest):
    return int(np.floor(np.log2(QMAX / largest)))


def quantise(layers, peaks):
    """(weights, biases, right shift, threshold) per conv; (weights, biases) for the dense layer."""
    q, fin = [], 0                                   # input spikes are plain 0 / 1
    for n, (w, b) in enumerate(layers):
        fw = frac_bits(w.abs().max().item())
        wq = np.round(w.numpy() * 2.0 ** fw).clip(-QMAX - 1, QMAX).astype(np.int64)
        bq = np.round(b.numpy() * 2.0 ** (fin + fw)).astype(np.int64)
        if n == 3:
            q.append((wq, bq, None, None))
            return q
        fv = frac_bits(peaks[n])                     # membrane scale; threshold 1.0 = 2^fv
        shift = fin + fw - fv
        assert shift > 0 and 0 <= fv < 15
        q.append((wq, bq, shift, 1 << fv))
        fin = 2                                      # a pooled count 0..4 means count / 4


def int_forward(q, x8):
    """x8: [6, T] int8. Integers only. Returns (5 scores, [counts of each pool], stats)."""
    x = encode(x8)
    stats = {"in_spikes": int(x.sum()), "spikes": [], "acc": 0, "clipped": 0}
    pooled = []
    for wq, bq, shift, th in q[:3]:
        padded = np.pad(x, ((0, 0), (PAD, PAD)))
        taps = np.lib.stride_tricks.sliding_window_view(padded, KSIZE, axis=1)
        acc = np.einsum("oik,ilk->ol", wq, taps) + bq[:, None]
        stats["acc"] = max(stats["acc"], int(np.abs(acc).max()))
        cur = (acc + (1 << (shift - 1))) >> shift
        v = np.zeros(len(cur), np.int64)
        out = np.zeros_like(cur)
        for t in range(cur.shape[1]):
            v = v - ((v + (1 << (LEAK - 1))) >> LEAK) + cur[:, t]
            stats["clipped"] += int(((v > QMAX) | (v < -QMAX - 1)).sum())
            v = np.clip(v, -QMAX - 1, QMAX)
            s = v > th
            v = v - th * s
            out[:, t] = s
        stats["spikes"].append(int(out.sum()))
        n = out.shape[1] // POOL
        x = out[:, : n * POOL].reshape(len(out), n, POOL).sum(2)
        pooled.append(x)
    wq, bq, _, _ = q[3]
    scores = wq @ x.reshape(-1) + bq
    stats["acc"] = max(stats["acc"], int(np.abs(scores).max()))
    return scores, pooled, stats


def write(name, parts):
    guard = name.upper().replace(".", "_")
    with open(os.path.join(OUT, name), "w", newline="\n") as fh:
        fh.write("/* generated by python/export_hls_snn.py - do not edit */\n"
                 "#ifndef %s\n#define %s\n\n%s\n#endif\n" % (guard, guard, "\n".join(parts)))


def main():
    os.makedirs(OUT, exist_ok=True)
    lengths = [gd.T]
    for _ in range(3):
        lengths.append(lengths[-1] // POOL)
    dims = [("S_T_IN", gd.T), ("S_KSIZE", KSIZE), ("S_PAD", PAD), ("S_POOL", POOL),
            ("S_N_CLASS", len(gd.CLASSES)), ("S_LEAK", LEAK), ("S_STEP", gd.SIGMA_STEP)]
    dims += [("S_C%d" % i, c) for i, c in enumerate(CH)]
    dims += [("S_L%d" % i, n) for i, n in enumerate(lengths)]
    dims += [("S_N_DENSE", CH[3] * lengths[3])]
    write("snn_dims.h", ["/* classes: %s */" % " ".join("%d=%s" % c for c in enumerate(gd.CLASSES)),
                         "".join("#define %-10s %d\n" % d for d in dims)])

    dense = [lengths[n] * CH[n] * CH[n + 1] * KSIZE for n in range(3)]
    widest = 0
    for filt in gd.FILTERS:
        net = ConvSNN()
        net.load_state_dict(torch.load(os.path.join(ROOT, "results", "final", "csnn_%s_final_s1.pt" % filt)))
        net.eval()
        layers = fold(net)
        _, _, xtr = load("train", filt)
        spikes = torch.from_numpy(np.stack([encode(x) for x in xtr.astype(np.int64)]).astype(np.float64))
        q = quantise(layers, float_peaks(layers, spikes))          # scales from TRAINING data

        parts = ["/* weights [out][in][k], dense weights [class][channel][time]\n"
                 "   I = (acc + (1 << (shift-1))) >> shift;  spike if v > threshold */"]
        for n, (wq, bq, shift, th) in enumerate(q[:3], 1):
            parts += [c_array("short", "SW%d_%s" % (n, filt), wq), c_array("long long", "SB%d_%s" % (n, filt), bq),
                      "#define S_SHIFT%d_%s %d\n#define S_TH%d_%s %d\n" % (n, filt, shift, n, filt, th)]
        parts += [c_array("short", "SWFC_%s" % filt, q[3][0]), c_array("long long", "SBFC_%s" % filt, q[3][1])]
        write("snn_weights_%s.h" % filt, parts)

        names, y, x = load("val", filt)
        results = [int_forward(q, xi.astype(np.int64)) for xi in x]
        scores = np.stack([r[0] for r in results])
        pred = scores.argmax(1)
        xs = np.stack([encode(xi) for xi in x.astype(np.int64)])
        with torch.no_grad():
            ref = net(torch.from_numpy(xs.transpose(0, 2, 1).astype(np.float32))).argmax(1).numpy()

        widest = max(widest, max(r[2]["acc"] for r in results))
        parts = ["/* inputs [test][channel][time] as int8, channels ax ay az gx gy gz\n"
                 "   order of the tests:\n%s */" % "".join("   %3d %s\n" % t for t in enumerate(names)),
                 "#define S_N_TEST_%s %d\n" % (filt, len(names)),
                 c_array("signed char", "STV_X_%s" % filt, x),
                 c_array("long long", "STV_SCORES_%s" % filt, scores),
                 c_array("signed char", "STV_PRED_%s" % filt, pred),
                 c_array("signed char", "STV_LABEL_%s" % filt, y),
                 "/* number of spikes per test: input, layer 1, 2, 3 */",
                 c_array("int", "STV_COUNT_%s" % filt, [[r[2]["in_spikes"]] + r[2]["spikes"] for r in results]),
                 "/* for test 0, to find the first wrong layer: input spikes, then each pool's counts */",
                 c_array("signed char", "STV0_SPIKES_%s" % filt, encode(x[0].astype(np.int64)))]
        parts += [c_array("signed char", "STV0_POOL%d_%s" % (n, filt), p) for n, p in enumerate(results[0][1], 1)]
        write("snn_tv_%s.h" % filt, parts)

        in_rate = np.mean([r[2]["in_spikes"] for r in results]) / (12 * gd.T)
        rates = [np.mean([r[2]["spikes"][n] for r in results]) / (CH[n + 1] * lengths[n]) for n in range(3)]
        # additions actually needed if only spikes that happened are processed (event driven)
        events = [in_rate] + rates[:2]
        event_ops = sum(d * r for d, r in zip(dense, events))
        print("%-3s shifts %s thresholds %s" % (filt, [s for _, _, s, _ in q[:3]], [t for _, _, _, t in q[:3]]))
        print("    val: float %d/%d, 16-bit integer %d/%d, same answer as float %d/%d, membrane clipped %d times"
              % ((ref == y).sum(), len(y), (pred == y).sum(), len(y), (pred == ref).sum(), len(y),
                 sum(r[2]["clipped"] for r in results)))
        print("    spike rate: input %.1f%%, layers %s;  conv operations dense %.2f M, spikes only %.2f M"
              % (100 * in_rate, " ".join("%.1f%%" % (100 * r) for r in rates), sum(dense) / 1e6, event_ops / 1e6))
    print("largest accumulator needs %d bits (signed)" % (widest.bit_length() + 1))
    print("written to", os.path.normpath(OUT))


if __name__ == "__main__":
    main()
