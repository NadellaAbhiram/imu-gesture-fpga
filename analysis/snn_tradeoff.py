r"""
snn_tradeoff.py - SNN spike-encoding trade-off table from the saved training runs (results\snn_v1\split and \xsess).
Each row: the encoding (delta / direct input / sigma-delta with step 16, 32, 64, with or without leak), validation accuracy,
held-out test accuracy on the normal split and on the unseen session, and the mean spike rate of the three spiking layers
(spikes per neuron per time step on the test set). All runs: FIR, 3 seeds where present. Writes results\snn_v1\tradeoff.md.
The encoding finally used was picked on the unseen pilot session (see the note in the output), which is a disclosure item.
"""
import glob
import json
import os
import re
from collections import defaultdict

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "results", "snn_v1")


def load(folder):
    out = defaultdict(list)
    for p in glob.glob(os.path.join(ROOT, folder, "csnn_fir_*_s*.json")):
        tag = re.match(r"csnn_fir_(.*)_s\d+\.json", os.path.basename(p)).group(1)
        d = json.load(open(p))
        out[tag].append(d)
    return out


def mean(x):
    return sum(x) / len(x)


def main():
    sp, xs = load("split"), load("xsess")
    tags = sorted(set(sp) | set(xs), key=lambda t: (not t.startswith("sigma32+leak4"), t))
    rows = ["| Encoding (tag) | seeds | val acc, split | test acc, split | test acc, unseen session | spike rate layer 1 / 2 / 3 (split) |",
            "|---|---|---|---|---|---|"]
    for t in tags:
        a, b = sp.get(t, []), xs.get(t, [])
        rate = "-"
        if a and a[0].get("spike_rates"):
            rate = " / ".join("%.0f %%" % (100 * mean([r["spike_rates"][i] for r in a])) for i in range(3))
        rows.append("| %s | %s | %s | %s | %s | %s |" % (
            t, "%d / %d" % (len(a), len(b)),
            "%.1f %%" % (100 * mean([r["val_acc"] for r in a])) if a else "-",
            "%.1f %%" % (100 * mean([r["test_acc"] for r in a])) if a else "-",
            "%.1f %%" % (100 * mean([r["test_acc"] for r in b])) if b else "-",
            rate))
    note = ["", "seeds = runs in the split / unseen-session folder. All rows use the FIR filter, 416 time steps (4 s at 104 Hz).",
            "Tags: delta = threshold crossing; direct = the filtered signal enters as a current; sigmaNN = sigma-delta encoder with step NN; "
            "leakK = membrane leak shift K; thetaX = firing threshold X. The encoding used in the final design is sigma32+leak4.",
            "Disclosure: sigma32+leak4 was chosen from the unseen-pilot-session column (and a later check on the split), not from validation accuracy alone, so its unseen-session number is optimistic."]
    open(os.path.join(ROOT, "tradeoff.md"), "w", encoding="utf8").write("# SNN encoding trade-off (FIR)\n\n" + "\n".join(rows) + "\n" + "\n".join(note) + "\n")
    print("\n".join(rows + note))


if __name__ == "__main__":
    main()
