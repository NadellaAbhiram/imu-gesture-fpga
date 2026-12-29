"""
evaluate_six.py - CNN and SNN, each with raw, FIR and IIR input, on the same test recordings.

  python evaluate_six.py

Runs the float networks and the 16-bit integer models (the reference the FPGA was compared with) on
training/data/live/test_20261222. Scales come from the training data only.
Writes results/six_configurations/summary.md: accuracy, precision, recall and confusion matrices (integer models).
"""
import os
import sys
import numpy as np
import torch

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "training", "python"))
import gesture_data as gd
import export_hls_cnn as ec
import export_hls_snn as es
from models import MODELS

FINAL = os.path.join(ROOT, "training", "results", "final")
OUT = os.path.join(ROOT, "results", "six_configurations")
TEST = os.path.join("..", "live", "test_20261222")       # relative to dataset_ext
N = len(gd.CLASSES)


def answers(model, filt):
    """(true class, float answer, integer answer) of every test recording"""
    net = MODELS[model](t=gd.T)
    net.load_state_dict(torch.load(os.path.join(FINAL, "%s_%s_final_s1.pt" % (model, filt)), map_location="cpu"))
    net.eval()
    xtr = ec.load("train", filt)[2]
    _, y, x = ec.load(TEST, filt)
    if model == "cnn":
        layers = ec.fold(net)
        q = ec.quantise(layers, ec.float_forward(layers, torch.from_numpy(xtr / 128.0))[1])
        inp = x.transpose(0, 2, 1).astype(np.float32) / 128.0
        integer = [ec.int_forward(q, xi)[0].argmax() for xi in x]
    else:
        layers = es.fold(net)
        enc = lambda a: np.stack([es.encode(v) for v in a.astype(np.int64)])
        q = es.quantise(layers, es.float_peaks(layers, torch.from_numpy(enc(xtr).astype(np.float64))))
        inp = enc(x).transpose(0, 2, 1).astype(np.float32)
        integer = [es.int_forward(q, xi.astype(np.int64))[0].argmax() for xi in x]
    with torch.no_grad():
        return y, net(torch.from_numpy(inp)).argmax(1).numpy(), np.array(integer)


head = ["| Configuration | Float | Integer | Same answer | " + " | ".join(gd.CLASSES) + " |", "|---" * (4 + N) + "|"]
matrices = []
for model, label in (("cnn", "CNN"), ("csnn", "SNN")):
    for filt in gd.FILTERS:
        y, fl, it = answers(model, filt)
        cm = np.zeros((N, N), int)
        np.add.at(cm, (y, it), 1)
        cells = ["%.2f, %.2f" % (cm[c, c] / max(cm[:, c].sum(), 1), cm[c, c] / max(cm[c].sum(), 1)) for c in range(N)]
        head.append("| %s %s | %d/%d | %d/%d | %d/%d | %s |" % (
            label, filt, (fl == y).sum(), len(y), (it == y).sum(), len(y), (fl == it).sum(), len(y), " | ".join(cells)))
        print(head[-1], flush=True)
        matrices += ["", "## %s %s" % (label, filt), "", "| drawn / answered | " + " | ".join(gd.CLASSES) + " |", "|---" * (N + 1) + "|"]
        matrices += ["| %s | %s |" % (gd.CLASSES[c], " | ".join(map(str, cm[c]))) for c in range(N)]
os.makedirs(OUT, exist_ok=True)
text = ["# Six configurations on the 50 test drawings", "", "Class columns: precision, recall of the integer model.", ""]
with open(os.path.join(OUT, "summary.md"), "w", encoding="utf8", newline="\n") as fh:
    fh.write("\n".join(text + head + matrices) + "\n")
