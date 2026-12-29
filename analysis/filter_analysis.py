r"""
filter_analysis.py - FIR and IIR filter analysis for the report. Reads training\data\dataset_ext (never writes there).

Writes to results\filter_analysis\:
  response.png   magnitude and group delay of both filters (float design and the integer coefficients used on the board)
  traces.png     raw / FIR / IIR for one circle recording (ay and gz)
  summary.txt    numbers: -3 dB point, attenuation, delay, poles (stability), noise, distortion, fixed vs float
"""
import os
import sys
import numpy as np
from scipy import signal
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "training", "python"))
import gesture_data as gd

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "results", "filter_analysis")
os.makedirs(OUT, exist_ok=True)
FS = gd.FS
lines = []


def say(s=""):
    print(s)
    lines.append(s)


# ---- filters: float design and integer (board) coefficients ----
fir_f = signal.firwin(31, gd.CUTOFF_HZ, fs=FS)
fir_i = gd.FIR_B / float(1 << gd.FIR_Q)
b_f, a_f = signal.butter(2, gd.CUTOFF_HZ, fs=FS)
b_i = gd.IIR_B / float(1 << gd.IIR_Q)
a_i = gd.IIR_A / float(1 << gd.IIR_Q)

w = np.linspace(0, FS / 2, 4000)
def mag_fir(b): return np.abs(signal.freqz(b, 1, w, fs=FS)[1])
def mag_iir(b, a): return np.abs(signal.freqz(b, a, w, fs=FS)[1])
H = {"FIR float": mag_fir(fir_f), "FIR integer": mag_fir(fir_i),
     "IIR float": mag_iir(b_f, a_f), "IIR integer": mag_iir(b_i, a_i)}

def f_at(h, level):
    i = np.argmax(h < level)
    return w[i]

say("== frequency response (sampling rate %d Hz, design cutoff %.1f Hz) ==" % (FS, gd.CUTOFF_HZ))
for k, h in H.items():
    row = " ".join("%d Hz: %.1f dB" % (f, 20 * np.log10(h[np.argmin(abs(w - f))] + 1e-12)) for f in (5, 10, 20, 30, 50))
    say("  %-12s -3 dB at %.1f Hz | %s" % (k, f_at(h, 10 ** (-3 / 20)), row))
say("  max difference integer vs float: FIR %.2e, IIR %.2e (linear gain)" % (
    np.max(abs(H["FIR integer"] - H["FIR float"])), np.max(abs(H["IIR integer"] - H["IIR float"]))))

# group delay
gd_fir = (len(fir_i) - 1) / 2.0                                  # linear phase: constant
wg, g_iir = signal.group_delay((b_i, a_i), w=w, fs=FS)
say("== delay ==")
say("  FIR: %.0f samples = %.0f ms (constant, linear phase)" % (gd_fir, gd_fir / FS * 1000))
for f in (0.5, 2, 5, 10):
    say("  IIR group delay at %4.1f Hz: %.1f samples = %.0f ms" % (f, g_iir[np.argmin(abs(w - f))], g_iir[np.argmin(abs(w - f))] / FS * 1000))

# stability: poles of the integer IIR
poles = np.roots(np.r_[1.0, a_i[1:]])
say("== IIR stability ==")
say("  poles of the integer coefficients: %s, radius %.4f (< 1: stable); float design radius %.4f" % (
    np.round(poles, 4), np.max(abs(poles)), np.max(abs(np.roots(a_f)))))
say("  FIR: no feedback, always stable")

# ---- recordings ----
D = os.path.join(ROOT, "training", "data", "dataset_ext")
data = sorted((d for d in gd.load([os.path.join(D, "train"), os.path.join(D, "val")])      # main session and the two friends
              if d[0].startswith(("pilot-abhiram_s1_", "friendA_", "friendB_"))), key=lambda d: d[0].split("pilot-")[-1])   # by class and number
say("== data: %d recordings, main session and two friends ==" % len(data))
idle = [v for n, c, v in data if c == 0]
gest = [v for n, c, v in data if c != 0]

def rest(v):                                                      # same offset as the board: mean of first 8 samples
    off = (v[:8].sum(0) + 4) >> 3
    return v - off

# fixed vs float on real recordings
dev_fir, dev_iir = [], []
for v in gest[:200]:
    x = rest(v)
    yf = np.stack([np.convolve(x[:, c], fir_f)[: len(x)] for c in range(6)], 1)
    dev_fir.append(np.max(abs(gd.fir(x) - yf)))
    yi = np.stack([signal.lfilter(b_f, a_f, x[:, c]) for c in range(6)], 1)
    dev_iir.append(np.max(abs(gd.iir(x) - yi)))
say("== fixed point vs float, 200 gesture recordings (raw counts) ==")
say("  FIR: max deviation %.2f counts, IIR: max deviation %.2f counts (sensor range +-32768)" % (max(dev_fir), max(dev_iir)))

# noise on idle recordings: std per channel, median over recordings, sorted by accelerometer/gyro
names = ["ax", "ay", "az", "gx", "gy", "gz"]
def stds(fn): return np.median([fn(rest(v)).std(0) for v in idle], axis=0)
s_raw = stds(lambda x: x)
s_fir = stds(gd.fir)
s_iir = stds(gd.iir)
say("== noise on %d idle recordings: median std in counts (and reduction) ==" % len(idle))
for c in range(6):
    say("  %s: raw %.1f  FIR %.1f (%.1fx)  IIR %.1f (%.1fx)" % (names[c], s_raw[c], s_fir[c], s_raw[c] / s_fir[c], s_iir[c], s_raw[c] / s_iir[c]))

# distortion of the gesture: how much of the movement survives. Compare to raw after removing the filter delay
def corr_rms(fn, delay):
    out = []
    for v in gest[:200]:
        x = rest(v)[:, [1, 5]].astype(float)
        y = fn(rest(v))[:, [1, 5]].astype(float)
        a = x[: len(x) - delay]
        b = y[delay:]
        out.append(np.sqrt(((a - b) ** 2).sum()) / np.sqrt((a ** 2).sum()))
    return np.median(out)
say("== distortion of the drawn movement (ay, gz), relative error vs raw, delay removed ==")
say("  FIR (delay 15): %.1f %%   IIR (delay 2): %.1f %%" % (100 * corr_rms(gd.fir, 15), 100 * corr_rms(gd.iir, 2)))

# ---- figures ----
fig, ax = plt.subplots(1, 2, figsize=(10, 3.6))
for k, h in H.items():
    ax[0].plot(w, 20 * np.log10(h + 1e-6), "--" if "float" in k else "-", label=k)
ax[0].set_ylim(-80, 5); ax[0].axvline(gd.CUTOFF_HZ, color="gray", lw=0.6)
ax[0].set_xlabel("Hz"); ax[0].set_ylabel("dB"); ax[0].set_title("magnitude"); ax[0].legend(fontsize=7)
ax[1].plot(w, np.full_like(w, gd_fir / FS * 1000), label="FIR")
ax[1].plot(w, g_iir / FS * 1000, label="IIR")
ax[1].set_xlabel("Hz"); ax[1].set_ylabel("ms"); ax[1].set_title("group delay"); ax[1].legend(fontsize=7)
fig.tight_layout(); fig.savefig(os.path.join(OUT, "response.png"), dpi=150); plt.close(fig)

name, cls, v = next(d for d in data if d[1] == 1)
x = rest(v)
fig, ax = plt.subplots(2, 1, figsize=(9, 5), sharex=True)
t = np.arange(len(x)) / FS
for r, c in enumerate((1, 5)):
    ax[r].plot(t, x[:, c], lw=0.8, label="raw")
    ax[r].plot(t, gd.fir(x)[:, c], lw=1.2, label="FIR")
    ax[r].plot(t, gd.iir(x)[:, c], lw=1.2, label="IIR")
    ax[r].set_ylabel(names[c] + " (counts)")
ax[0].legend(fontsize=7); ax[1].set_xlabel("s"); ax[0].set_title(name)
fig.tight_layout(); fig.savefig(os.path.join(OUT, "traces.png"), dpi=150); plt.close(fig)

with open(os.path.join(OUT, "summary.txt"), "w") as f:
    f.write("\n".join(lines) + "\n")
print("written to", OUT)
