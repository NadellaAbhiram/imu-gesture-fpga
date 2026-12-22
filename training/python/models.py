"""CNN and SNN sized for the PYNQ-Z2 (Zynq-7020: 220 DSP, 140 BRAM36, 53k LUT).

Both take a [batch, T, channels] input. The layers are limited to things that are easy in HLS:
1-D convolution, max / average pooling by 4, ReLU or LIF with a shift-based leak, one dense layer.
BatchNorm is used in training only in the sense that it can be folded into the weights and bias.
"""
import torch
import torch.nn as nn
import torch.nn.functional as F


class CNN(nn.Module):
    """6x416 -> conv16 -> pool4 -> conv32 -> pool4 -> conv32 -> pool4 -> dense 5"""

    def __init__(self, n_cls=5, ch=(16, 32, 32), k=5, t=416):
        super().__init__()
        layers, cin = [], 6
        for c in ch:
            layers += [nn.Conv1d(cin, c, k, padding=k // 2, bias=False), nn.BatchNorm1d(c),
                       nn.ReLU(), nn.MaxPool1d(4)]
            cin = c
        self.features = nn.Sequential(*layers)
        self.drop = nn.Dropout(0.3)
        self.fc = nn.Linear(ch[-1] * (t // 64), n_cls)

    def forward(self, x):
        return self.fc(self.drop(self.features(x.transpose(1, 2)).flatten(1)))


class _Spike(torch.autograd.Function):
    @staticmethod
    def forward(ctx, v):
        ctx.save_for_backward(v)
        return (v > 0).float()

    @staticmethod
    def backward(ctx, g):
        v, = ctx.saved_tensors
        return g / (1 + 10 * v.abs()) ** 2          # fast-sigmoid surrogate gradient


spike = _Spike.apply


def lif(cur, leak_shift):
    """cur: [B, C, L] input current over L time steps. v <- v - v/2^k + I, spike and subtract 1."""
    beta = 1 - 2.0 ** -leak_shift
    v = torch.zeros_like(cur[:, :, 0])
    out = []
    for i_t in cur.unbind(2):
        v = beta * v + i_t
        s = spike(v - 1.0)
        v = v - s
        out.append(s)
    return torch.stack(out, 2)


class ConvSNN(nn.Module):
    """Spiking 1-D CNN on the 12 spike trains (sigma-delta encoder): (conv -> LIF -> sum-pool 4) x 3 -> dense 5"""

    def __init__(self, n_cls=5, ch=(24, 32, 32), k=7, leak_shift=4, t=416):
        super().__init__()
        self.convs, self.norms = nn.ModuleList(), nn.ModuleList()
        cin = 12
        for c in ch:
            self.convs.append(nn.Conv1d(cin, c, k, padding=k // 2, bias=False))
            self.norms.append(nn.BatchNorm1d(c))
            cin = c
        self.k = leak_shift
        self.drop = nn.Dropout(0.3)
        self.fc = nn.Linear(ch[-1] * (t // 64), n_cls)
        self.rates = []

    def forward(self, x):
        x = x.transpose(1, 2)
        self.rates = []
        for conv, norm in zip(self.convs, self.norms):
            s = lif(norm(conv(x)), self.k)
            self.rates.append(s.mean().item())
            x = F.avg_pool1d(s, 4)                  # spike count / 4
        return self.fc(self.drop(x.flatten(1)))


class RecurrentSNN(nn.Module):
    """12 spike inputs -> 64 recurrent LIF -> 5 leaky integrators, read out over 4 time segments."""

    def __init__(self, n_cls=5, hidden=64, leak_shift=4):
        super().__init__()
        self.inp = nn.Linear(12, hidden)
        self.rec = nn.Linear(hidden, hidden, bias=False)
        with torch.no_grad():
            self.rec.weight *= 0.3
            self.inp.weight *= 2.0
        self.beta = 1 - 2.0 ** -leak_shift
        self.out = nn.Linear(hidden * 4, n_cls)
        self.rates = []

    def forward(self, x):
        cur = self.inp(x)
        v = torch.zeros(x.shape[0], self.rec.in_features)
        s = torch.zeros_like(v)
        spikes = []
        for i_t in cur.unbind(1):
            v = self.beta * v + i_t + self.rec(s)
            s = spike(v - 1.0)
            v = v - s
            spikes.append(s)
        h = torch.stack(spikes, 1)
        self.rates = [h.mean().item()]
        seg = h.reshape(h.shape[0], 4, h.shape[1] // 4, h.shape[2]).mean(2)   # spike rate per quarter
        return self.out(seg.flatten(1) * 4)


MODELS = {"cnn": CNN, "csnn": ConvSNN, "rsnn": RecurrentSNN}


def cost(name):
    """(parameters, dense multiply-accumulates per window)."""
    m = MODELS[name]()
    params = sum(p.numel() for n, p in m.named_parameters() if "norm" not in n and not
                 (name == "cnn" and n.startswith("features") and p.dim() == 1))
    macs, length = 0, 416
    if name == "rsnn":
        macs = 416 * (12 * 64 + 64 * 64) + 4 * 64 * 5
    else:
        convs = [x for x in m.modules() if isinstance(x, nn.Conv1d)]
        for c in convs:
            macs += length * c.in_channels * c.out_channels * c.kernel_size[0]
            length //= 4
        macs += m.fc.in_features * m.fc.out_features
    return params, macs


if __name__ == "__main__":
    for n in MODELS:
        p, macs = cost(n)
        print("%-5s parameters %6d   MAC/window %.2f M" % (n, p, macs / 1e6))
