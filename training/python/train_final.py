"""FINAL model: train on dataset_final/train (everyone), pick the epoch on val. No test set.

  python train_split.py --model cnn --filter fir
The test score is computed once, with the epoch chosen on the validation set.
"""
import argparse
import copy
import json
import os
import time

import numpy as np
import torch
import torch.nn.functional as F

import gesture_data as gd
from models import MODELS

HERE = os.path.dirname(os.path.abspath(__file__))
DATA = os.path.join(HERE, "..", "data", "dataset_ext")
OUT = os.path.join(HERE, "..", "results", "final")


def int8_weights(net):
    """Copy of net with every conv / dense weight rounded to int8 (one power-of-two scale per layer)."""
    q = copy.deepcopy(net)
    for m in q.modules():
        if isinstance(m, (torch.nn.Conv1d, torch.nn.Linear)):
            w = m.weight.data
            scale = 2.0 ** np.floor(np.log2(127 / w.abs().max().item()))
            w.copy_(torch.round(w * scale).clamp(-128, 127) / scale)
    return q


def predict(net, x):
    net.eval()
    with torch.no_grad():
        return torch.cat([net(b).argmax(1) for b in x.split(256)]).numpy()


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--model", choices=["cnn", "csnn"], default="cnn")
    p.add_argument("--filter", choices=gd.FILTERS, default="fir")
    p.add_argument("--T", type=int, default=416)
    p.add_argument("--ch", type=int, nargs=3)
    p.add_argument("--k", type=int)
    p.add_argument("--leak", type=int)
    p.add_argument("--theta", type=float, default=1.0, help="scale on the delta-encoder steps")
    p.add_argument("--copies", type=int, default=0)
    p.add_argument("--epochs", type=int, default=0)
    p.add_argument("--seed", type=int, default=1)
    p.add_argument("--tag", default="base")
    args = p.parse_args()
    cnn = args.model == "cnn"
    copies = args.copies or (12 if cnn else 8)
    epochs = args.epochs or (25 if cnn else 20)

    torch.set_num_threads(2)
    torch.manual_seed(args.seed)
    rng = np.random.default_rng(args.seed)
    gd.T = args.T
    gd.THETA = np.round(gd.THETA * args.theta).astype(np.int64)

    def encode(w):
        if cnn:
            return torch.from_numpy(gd.to_int8(w).astype(np.float32) / 128.0)
        return torch.from_numpy(gd.spike_encode(w).astype(np.float32))

    sets = {}
    for part in ("train", "val"):
        recs = gd.load([os.path.join(DATA, part)])
        xs = [gd.preprocess(r[2], args.filter) for r in recs]
        sets[part] = (recs, xs, np.array([r[1] for r in recs], dtype=np.int64),
                      encode(np.stack([gd.window(x, gd.onset(x)) for x in xs])))
    recs, xs, y, _ = sets["train"]
    w = np.stack([gd.window(x, gd.onset(x)) if j == 0 else gd.augment(x, rng)
                  for x in xs for j in range(copies)])
    xtr, ytr = encode(w), torch.from_numpy(np.repeat(y, copies))
    del w

    kw = {"t": args.T}
    if args.ch:
        kw["ch"] = tuple(args.ch)
    if args.k:
        kw["k"] = args.k
    if args.leak:
        kw["leak_shift"] = args.leak
    net = MODELS[args.model](**kw)
    opt = torch.optim.AdamW(net.parameters(), lr=3e-3, weight_decay=0.02)
    steps = epochs * int(np.ceil(len(xtr) / 64))
    sch = torch.optim.lr_scheduler.OneCycleLR(opt, 6e-3, total_steps=steps)

    _, _, yval, xval = sets["val"]
    best, history, t0 = None, [], time.time()
    for ep in range(epochs):
        net.train()
        losses = []
        for b in torch.randperm(len(xtr)).split(64):
            opt.zero_grad()
            loss = F.cross_entropy(net(xtr[b]), ytr[b])
            loss.backward()
            torch.nn.utils.clip_grad_norm_(net.parameters(), 1.0)
            opt.step()
            sch.step()
            losses.append(loss.item())
        net.eval()
        with torch.no_grad():
            out = torch.cat([net(b) for b in xval.split(256)])
        acc = float((out.argmax(1).numpy() == yval).mean())
        vloss = F.cross_entropy(out, torch.from_numpy(yval)).item()
        history.append([float(np.mean(losses)), vloss, acc])
        print("ep %2d  train loss %.3f  val loss %.3f  val acc %.3f  (%.0f s)" %
              (ep, history[-1][0], vloss, acc, time.time() - t0), flush=True)
        if best is None or (acc, -vloss) > best[0]:
            best = ((acc, -vloss), ep, copy.deepcopy(net.state_dict()))

    net.load_state_dict(best[2])
    res = dict(vars(args), best_epoch=best[1], val=best[0][0], history=history,
               parameters=sum(p.numel() for n, p in net.named_parameters() if p.dim() > 1))
    for part in ("train", "val"):
        recs, _, yy, x = sets[part]
        pred = predict(net, x)
        cm = np.zeros((5, 5), int)
        for a, b in zip(yy, pred):
            cm[a, b] += 1
        res[part + "_acc"] = float((pred == yy).mean())
        res[part + "_confusion"] = cm.tolist()
        res[part + "_wrong"] = [[recs[i][0], gd.CLASSES[pred[i]]] for i in np.nonzero(pred != yy)[0]]
    _, _, yv, xv = sets["val"]
    res["val_acc_int8_weights"] = float((predict(int8_weights(net), xv) == yv).mean())
    res["spike_rates"] = getattr(net, "rates", None)
    os.makedirs(OUT, exist_ok=True)
    name = "%s_%s_%s_s%d" % (args.model, args.filter, args.tag, args.seed)
    torch.save(net.state_dict(), os.path.join(OUT, name + ".pt"))
    with open(os.path.join(OUT, name + ".json"), "w") as fh:
        json.dump(res, fh)
    print(name, "train %.3f val %.3f (int8 weights %.3f)" %
          (res["train_acc"], res["val_acc"], res["val_acc_int8_weights"]))


if __name__ == "__main__":
    main()
