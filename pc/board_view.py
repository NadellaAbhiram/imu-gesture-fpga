r"""
board_view.py - PC view of the FPGA board: its own answers, its own times and the samples it measured.

The board does the recognition (cnn_live, snn_live or dfx_live firmware). This program only shows what the board sends,
nothing is computed here. The lines it understands are described in results\uart_pc\protocol.md.

  python board_view.py --port COM7              live (close other programs that hold the port, e.g. a terminal)
  python board_view.py --port COM7 --log        also write every received line to results\board_view\<time>.log
  python board_view.py --replay log.log         play back a saved log in the window
  python board_view.py --replay log.log --headless [--export tables.md]    print the tables as text / write them as Markdown

Tabs
  Live              the six answers (CNN / SNN x raw / FIR / IIR) of the last drawing, the sensor traces, "what did I draw" buttons
  Six configurations  one row per model + filter: answers, accuracy (from the labels you gave), times
  Performance       mean / min / max of every time the board measured, swap times, sampling rate
  Drawings          one row per drawing with all six answers and whether the two networks agree
  Link              one row per recording: samples announced / received, sequence, timestamps, FPGA timeouts
  Messages          what happened, newest last

Keys in the window (same letters as on the board's terminal)
  S start / stop recording    F next LED filter    N swap CNN <-> SNN    A auto swap on / off    D samples on / off
  ?  status                   1..5  label the last drawing: idle circle square triangle stroke    E export tables
"""
import argparse
import os
import queue
import sys
import threading
import time

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "results", "board_view")
CLASSES = ["idle", "circle", "square", "triangle", "stroke"]
FILTERS = ["raw", "fir", "iir"]
FILTER_LABEL = {"raw": "raw", "fir": "FIR", "iir": "IIR"}
MODELS = ["CNN", "SNN"]
CH = ["ax", "ay", "az", "gx", "gy", "gz"]
CONFIGS = [(m, f) for m in MODELS for f in FILTERS]
GLYPH = {"idle": "\u2205", "circle": "\u25cb", "square": "\u25a1", "triangle": "\u25b3", "stroke": "\u2571", "-": " "}


def shown(g):
    """Shape symbol and name, e.g. '○ circle'."""
    return "%s %s" % (GLYPH.get(g, "?"), g) if g in GLYPH and g != "-" else g


def load_temperatures():
    """One temperature per network and filter (python/score_calibration.py); without the file the spread of the scores is used."""
    try:
        import json
        return json.load(open(os.path.join(HERE, "..", "results", "uart_pc", "confidence_temperatures.json")))
    except (OSError, ValueError):
        return {}
TEMPS = load_temperatures()


def probabilities(model, filt, scores):
    """Softmax of score / T over the five classes, in percent as fractions 0..1."""
    import math
    T = TEMPS.get("%s_%s" % (model, filt))
    if not T:
        m = sum(scores) / len(scores)
        T = max(1.0, (sum((x - m) ** 2 for x in scores) / len(scores)) ** 0.5)
    top = max(scores)
    e = [math.exp((x - top) / T) for x in scores]
    z = sum(e)
    return [x / z for x in e]


def kv(fields):
    d = {}
    for f in fields:
        if "=" in f:
            k, v = f.split("=", 1)
            d[k] = v
    return d


def stats(values):
    """(mean, min, max) of a list, or None."""
    return (sum(values) / len(values), min(values), max(values)) if values else None


# ------------------------------------------------------------------ parsing and bookkeeping
class Link:
    """Parses the board's lines one at a time and keeps everything the tables need."""

    def __init__(self):
        self.info = {}
        self.rows, self.announced = [], None
        self.rec = None                       # last finished recording
        self.recordings = []                  # one dict per finished recording (without the samples)
        self.drawings = {}                    # seq -> {(model, filter): {gesture, scores, time{}, spikes{}}}
        self.order = []                       # seqs in the order they appeared
        self.labels = {}                      # seq -> class the user says was drawn
        self.swaps = []                       # dicts of the SWAP lines
        self.times = {c: {} for c in CONFIGS}  # (model, filter) -> {key: [values]}
        self.bad_lines = 0
        self.discarded = 0
        self.messages = []
        self.version = 0                      # grows with every change, the window redraws when it moves

    def say(self, text):
        self.messages.append("%s  %s" % (time.strftime("%H:%M:%S"), text))

    def feed(self, line):
        line = line.strip()
        if not line:
            return
        f = line.split(",")
        tag = f[0]
        try:
            self._feed(tag, f, line)
        except (ValueError, IndexError, KeyError):
            self.bad_lines += 1               # a damaged line is counted, never trusted
        self.version += 1

    def _feed(self, tag, f, line):
        if tag == "INFO":
            self.info = kv(f[1:])
        elif tag == "SWAP":
            d = kv(f[1:])
            d["to"] = f[1].split("=", 1)[1] if len(f) > 1 and f[1].startswith("to=") else "?"
            if "total_us" in d:
                for k in ("total_us", "stop_us", "decouple_us", "pcap_us", "restart_us"):
                    d[k] = int(d[k])
                self.swaps.append(d)
                self.say("network swapped to %s in %.1f ms (PCAP %.1f ms)" % (d["to"], d["total_us"] / 1000, d["pcap_us"] / 1000))
            else:
                self.say("SWAP to %s FAILED" % d["to"])
        elif tag == "REC_START":
            self.rows, self.announced = [], None
            self.say("recording ...")
        elif tag == "REC_STOP":
            self.say("stopped, the board has %s samples" % f[1])
        elif tag == "REC_DISCARD":
            self.discarded += 1
            self.say("the board discarded the recording: %s" % ",".join(f[1:]))
        elif tag == "REC_BEGIN":
            self.rows, self.announced = [], int(f[3])
        elif tag == "D":
            if len(f) != 9:
                raise ValueError
            self.rows.append([int(x) for x in f[1:]])
        elif tag == "REC_END":
            self._finish(int(f[1]), int(f[2]), int(f[3]))
        elif tag == "RESULT":
            d = kv(f[1:])
            d["scores"] = [int(x) for x in d["scores"].split(";")]
            seq, key = int(d["seq"]), (d["model"].upper(), d["filter"].lower())
            if seq not in self.drawings:
                self.drawings[seq] = {}
                self.order.append(seq)
            probs = probabilities(key[0], key[1], d["scores"])
            self.drawings[seq][key] = dict(gesture=d["gesture"], scores=d["scores"], probs=probs, conf=max(probs), time={}, spikes={})
        elif tag == "TIME":
            d = kv(f[1:])
            seq, filt = int(d["seq"]), d["filter"].lower()
            model = "CNN" if "cnn_us" in d else "SNN" if "snn_us" in d else None
            t = {"weights": int(d["weights_us"]), "prep": int(d["prep_us"]), "input": int(d["input_us"]),
                 "net": int(d["cnn_us" if model == "CNN" else "snn_us"]), "read": int(d["read_us"])}
            t["pipeline"] = t["prep"] + t["input"] + t["net"] + t["read"]
            self.drawings.get(seq, {}).get((model, filt), {}).setdefault("time", {}).update(t)
            for k, v in t.items():
                self.times[(model, filt)].setdefault(k, []).append(v)
        elif tag == "SPIKES":
            d = kv(f[1:])
            seq, filt = int(d["seq"]), d["filter"].lower()
            sp = {k: int(d[k]) for k in ("input", "l1", "l2", "l3") if k in d}
            self.drawings.get(seq, {}).get(("SNN", filt), {}).setdefault("spikes", {}).update(sp)
        # other lines (boot text, ">>> ..." summary, keys help) are ignored

    def _finish(self, n_end, dur_us, timeouts):
        rows = self.rows
        t = [r[1] for r in rows]
        gaps = [b - a for a, b in zip(t, t[1:])]
        seq_ok = all(b[0] - a[0] == 1 for a, b in zip(rows, rows[1:]))
        rec = dict(no=len(self.recordings) + 1, n=len(rows), announced=self.announced, n_end=n_end, dur_us=dur_us,
                   timeouts=timeouts, count_ok=(len(rows) == self.announced == n_end), seq_ok=seq_ok,
                   monotonic=all(g > 0 for g in gaps) if gaps else True,
                   max_gap_ms=max(gaps) / 1000 if gaps else 0.0,
                   rate=(len(rows) - 1) / ((t[-1] - t[0]) / 1e6) if len(t) > 1 and t[-1] > t[0] else 0.0,
                   bad_lines=self.bad_lines)
        rec["ok"] = rec["count_ok"] and seq_ok and rec["monotonic"] and timeouts == 0
        self.recordings.append(rec)
        self.rec = dict(rec, rows=rows)
        self.say("recording %d received: %d samples, %s, %.1f Hz, longest gap %.1f ms, FPGA missed %d" % (
            rec["no"], rec["n"], "all there" if rec["ok"] else "PROBLEM", rec["rate"], rec["max_gap_ms"], timeouts))

    # ---- what the tables need
    def latest_seq(self):
        return self.order[-1] if self.order else None

    def label(self, cls):
        seq = self.latest_seq()
        if seq is None:
            return False
        self.labels[seq] = cls
        self.say("drawing #%d labelled '%s'" % (seq, cls))
        self.version += 1
        return True


# ------------------------------------------------------------------ tables (rows of text, used by the window and the text output)
def six_table(link):
    head = ["Model", "Filter", "Latest answer", "Conf.", "Mean conf.", "Best score", "n", "Correct", "Weights us", "Prep us", "Input us", "Net us",
            "Read us", "Pipeline us", "Spikes L1/L2/L3"]
    rows = []
    for m, f in CONFIGS:
        n, last, ok, lab, confs, lastd = 0, "-", 0, 0, [], None
        for seq in link.order:
            d = link.drawings[seq].get((m, f))
            if not d:
                continue
            n += 1
            last, lastd = d["gesture"], d
            confs.append(d["conf"])
            if seq in link.labels:
                lab += 1
                ok += d["gesture"] == link.labels[seq]
        t = link.times[(m, f)]

        def mean(k):
            return "%d" % round(sum(t[k]) / len(t[k])) if t.get(k) else "-"
        sp = [link.drawings[s][(m, f)]["spikes"] for s in link.order if (m, f) in link.drawings[s] and link.drawings[s][(m, f)]["spikes"]]
        spk = "/".join("%d" % round(sum(x[k] for x in sp) / len(sp)) for k in ("l1", "l2", "l3")) if sp else "-"
        rows.append([m, FILTER_LABEL[f], shown(last), ("%.0f %%" % (100 * lastd["conf"])) if lastd else "-",
                     ("%.0f %%" % (100 * sum(confs) / len(confs))) if confs else "-", str(max(lastd["scores"])) if lastd else "-", str(n), ("%d / %d" % (ok, lab)) if lab else "no labels", mean("weights"),
                     mean("prep"), mean("input"), mean("net"), mean("read"), mean("pipeline"), spk])
    return head, rows


def agreement_table(link):
    head = ["Filter", "Drawings with both networks", "CNN = SNN", "Agreement"]
    rows = []
    for f in FILTERS:
        both = [s for s in link.order if ("CNN", f) in link.drawings[s] and ("SNN", f) in link.drawings[s]]
        same = sum(link.drawings[s][("CNN", f)]["gesture"] == link.drawings[s][("SNN", f)]["gesture"] for s in both)
        rows.append([FILTER_LABEL[f], str(len(both)), str(same), ("%.0f %%" % (100 * same / len(both))) if both else "-"])
    return head, rows


def performance_table(link):
    head = ["Measurement", "Mean", "Min", "Max", "Count", "Unit"]
    rows = []

    def add(name, vals, unit, div=1.0):
        s = stats([v / div for v in vals])
        rows.append([name] + (["%.1f" % x if div != 1 else "%d" % round(x) for x in s] + [str(len(vals)), unit] if s else ["-", "-", "-", "0", unit]))
    for m in MODELS:
        for key, label in (("net", "network in the PL"), ("pipeline", "pipeline (prep + input + network + read)")):
            vals = [v for f in FILTERS for v in link.times[(m, f)].get(key, [])]
            add("%s %s" % (m, label), vals, "us")
    for f in FILTERS:
        vals = [v for m in MODELS for v in link.times[(m, f)].get("prep", [])]
        add("preprocessing on the ARM, %s" % FILTER_LABEL[f], vals, "us")
    add("swap, total", [s["total_us"] for s in link.swaps], "ms", 1000.0)
    add("swap, PCAP load", [s["pcap_us"] for s in link.swaps], "ms", 1000.0)
    add("swap, stop + decouple + restart", [s["stop_us"] + s["decouple_us"] + s["restart_us"] for s in link.swaps], "us")
    rates = [r["rate"] for r in link.recordings]
    s = stats(rates)
    rows.append(["sampling rate"] + (["%.2f" % x for x in s] + [str(len(rates)), "Hz"] if s else ["-", "-", "-", "0", "Hz"]))
    s = stats([r["max_gap_ms"] for r in link.recordings])
    rows.append(["longest gap between samples"] + (["%.1f" % x for x in s] + [str(len(link.recordings)), "ms"] if s else ["-", "-", "-", "0", "ms"]))
    return head, rows


def drawings_table(link):
    head = ["#", "Drawn"] + ["%s %s" % (m, FILTER_LABEL[f]) for m, f in CONFIGS] + ["Networks agree (IIR)"]
    rows = []
    for seq in link.order:
        d = link.drawings[seq]
        cells = ["%s %.0f %%" % (GLYPH.get(d[c]["gesture"], "?"), 100 * d[c]["conf"]) if c in d else "-" for c in CONFIGS]
        a, b = d.get(("CNN", "iir")), d.get(("SNN", "iir"))
        agree = "-" if not (a and b) else "yes" if a["gesture"] == b["gesture"] else "NO"
        rows.append([str(seq), shown(link.labels[seq]) if seq in link.labels else "?"] + cells + [agree])
    return head, rows


def link_table(link):
    head = ["Recording", "Announced", "Received", "Sequence", "Timestamps", "Rate Hz", "Longest gap ms", "FPGA timeouts", "Result"]
    rows = []
    for r in link.recordings:
        rows.append([str(r["no"]), str(r["announced"]), str(r["n"]), "ok" if r["seq_ok"] else "BROKEN",
                     "increasing" if r["monotonic"] else "NOT increasing", "%.2f" % r["rate"], "%.1f" % r["max_gap_ms"],
                     str(r["timeouts"]), "ok" if r["ok"] else "PROBLEM"])
    return head, rows


def md_table(head, rows):
    out = ["| " + " | ".join(head) + " |", "|" + "|".join("---" for _ in head) + "|"]
    out += ["| " + " | ".join(r) + " |" for r in rows]
    return "\n".join(out)


def text_table(head, rows):
    w = [max(len(h), *(len(r[i]) for r in rows)) if rows else len(h) for i, h in enumerate(head)]
    line = lambda r: "  ".join(c.ljust(w[i]) for i, c in enumerate(r))
    return "\n".join([line(head), "  ".join("-" * x for x in w)] + [line(r) for r in rows])


def sections(link):
    return [("Six configurations", six_table(link)), ("CNN against SNN", agreement_table(link)),
            ("Performance measured by the board", performance_table(link)), ("Drawings", drawings_table(link)),
            ("Link checks", link_table(link))]


def report_text(link, markdown=False):
    out = []
    if link.info:
        out.append("Firmware %s%s, sampling %s Hz, link: %d recordings, %d unreadable lines, %d discarded." % (
            link.info.get("fw", "?"), " (network " + link.info["net"] + ")" if "net" in link.info else "", link.info.get("sample_hz", "?"),
            len(link.recordings), link.bad_lines, link.discarded))
    for title, (head, rows) in sections(link):
        out.append(("## " if markdown else "\n") + title)
        out.append(md_table(head, rows) if markdown else text_table(head, rows))
    return "\n\n".join(out) if markdown else "\n".join(out)


# ------------------------------------------------------------------ sources
def serial_source(s, q, stop, logfile):
    s.write(b"?")                                     # ask for a status line
    buf = b""
    while not stop.is_set():
        data = s.read(4096)
        if data:
            buf += data
            *lines, buf = buf.split(b"\n")
            for l in lines:
                text = l.decode(errors="replace").strip()
                if logfile:
                    logfile.write(text + "\n"); logfile.flush()
                if text.startswith("INFO,") and "send_samples=0" in text:
                    s.write(b"d")                     # 'd' toggles on the board, so it is sent only when sending is off
                q.put(text)


def replay_source(path, q, stop, delay):
    for l in open(path, errors="replace"):
        if stop.is_set():
            return
        q.put(l.strip())
        if delay:
            time.sleep(delay)


# ------------------------------------------------------------------ window
COL = dict(bg="#f4f6f8", panel="#ffffff", ink="#1f2933", sub="#6b7785", line="#d5dbe1", accent="#1f6feb",
           good="#1a7f37", bad="#cf222e", warn="#9a6700", head="#17324d")
CLASS_COL = {"idle": "#8b98a5", "circle": "#1f6feb", "square": "#8250df", "triangle": "#d4731a", "stroke": "#1a7f37", "-": "#c5ccd3"}


def run_window(link, q, stop, port_write, source_name):
    import tkinter as tk
    from tkinter import ttk
    import matplotlib
    matplotlib.use("TkAgg")
    from matplotlib.backends.backend_tkagg import FigureCanvasTkAgg
    from matplotlib.figure import Figure

    root = tk.Tk()
    root.title("Gesture board view")
    sw, sh = root.winfo_screenwidth(), root.winfo_screenheight()
    root.geometry("%dx%d+10+10" % (min(1360, sw - 30), min(860, sh - 90)))
    root.configure(bg=COL["bg"])
    style = ttk.Style(root)
    style.theme_use("clam")
    style.configure(".", background=COL["bg"], foreground=COL["ink"], font=("Segoe UI", 10))
    style.configure("TNotebook", background=COL["bg"], borderwidth=0)
    style.configure("TNotebook.Tab", padding=(16, 7), font=("Segoe UI", 10, "bold"))
    style.map("TNotebook.Tab", background=[("selected", COL["panel"])], foreground=[("selected", COL["accent"])])
    style.configure("Treeview", rowheight=26, background=COL["panel"], fieldbackground=COL["panel"], font=("Segoe UI", 10))
    style.configure("Treeview.Heading", background=COL["head"], foreground="white", font=("Segoe UI", 10, "bold"), padding=6)
    style.map("Treeview.Heading", background=[("active", COL["head"])])
    style.configure("Key.TButton", padding=(10, 6), font=("Segoe UI", 10, "bold"))
    style.configure("Chip.TLabel", background=COL["panel"], padding=(10, 4), font=("Segoe UI", 9))

    # ---- top bar: connection chips and the key buttons
    top = tk.Frame(root, bg=COL["head"])
    top.pack(fill="x")
    tk.Label(top, text="Gesture board view", bg=COL["head"], fg="white", font=("Segoe UI", 15, "bold")).pack(side="left", padx=16, pady=10)
    chips = {}
    for name in ("link", "fw", "net", "auto", "samples", "led"):
        chips[name] = tk.Label(top, text="", bg="#27496d", fg="white", font=("Segoe UI", 9), padx=10, pady=4)
        chips[name].pack(side="left", padx=4)

    bar = tk.Frame(root, bg=COL["bg"])
    bar.pack(fill="x", padx=12, pady=(10, 4))
    btns = []

    def key_button(text, key, action, hint):
        b = ttk.Button(bar, text="%s  [%s]" % (text, key), style="Key.TButton", command=action)
        b.pack(side="left", padx=3)
        btns.append(b)
        return b
    send = (lambda c: (lambda: port_write(c))) if port_write else (lambda c: (lambda: link.say("replay: the board is not connected")))
    key_button("Start / stop recording", "S", send(b"s"), "record")
    key_button("Swap CNN / SNN", "N", send(b"n"), "swap")
    key_button("Auto swap", "A", send(b"a"), "auto")
    key_button("LED filter", "F", send(b"f"), "led")
    key_button("Samples", "D", send(b"d"), "samples")
    key_button("Status", "?", send(b"?"), "status")
    ttk.Separator(bar, orient="vertical").pack(side="left", fill="y", padx=8)
    export_path = {"last": ""}

    def export():
        os.makedirs(OUT, exist_ok=True)
        p = os.path.abspath(os.path.join(OUT, "tables_" + time.strftime("%Y%m%d_%H%M%S") + ".md"))
        open(p, "w", encoding="utf8").write("# Board view tables\n\n" + report_text(link, markdown=True) + "\n")
        export_path["last"] = p
        link.say("tables saved to " + p)
    ttk.Button(bar, text="Save tables  [E]", style="Key.TButton", command=export).pack(side="left", padx=3)

    # ---- notebook
    nb = ttk.Notebook(root)
    nb.pack(fill="both", expand=True, padx=12, pady=(4, 0))
    tabs = {}
    for name in ("Live", "Six configurations", "Performance", "Drawings", "Link", "Messages"):
        fr = tk.Frame(nb, bg=COL["panel"])
        nb.add(fr, text=name)
        tabs[name] = fr

    # ---- Live tab: six cards, labelling buttons, traces
    live = tabs["Live"]
    cards_fr = tk.Frame(live, bg=COL["panel"])
    cards_fr.pack(fill="x", padx=14, pady=(8, 2))
    cards = {}
    tk.Label(cards_fr, text="", bg=COL["panel"], width=6).grid(row=0, column=0)
    for j, f in enumerate(FILTERS):
        tk.Label(cards_fr, text=FILTER_LABEL[f] + " filter", bg=COL["panel"], fg=COL["sub"], font=("Segoe UI", 10, "bold")).grid(row=0, column=j + 1)
    for i, m in enumerate(MODELS):
        tk.Label(cards_fr, text=m, bg=COL["panel"], fg=COL["ink"], font=("Segoe UI", 14, "bold"), width=6).grid(row=i + 1, column=0)
        for j, f in enumerate(FILTERS):
            c = tk.Frame(cards_fr, bg=CLASS_COL["-"])
            c.grid(row=i + 1, column=j + 1, padx=8, pady=6, sticky="nsew")
            icon = tk.Canvas(c, width=64, height=64, bg=CLASS_COL["-"], highlightthickness=0)
            icon.grid(row=0, column=0, rowspan=3, padx=(10, 6), pady=2)
            name = tk.Label(c, text="-", bg=CLASS_COL["-"], fg="white", font=("Segoe UI", 15, "bold"), anchor="w")
            name.grid(row=0, column=1, sticky="w")
            pct = tk.Label(c, text="", bg=CLASS_COL["-"], fg="white", font=("Segoe UI", 18, "bold"), anchor="w")
            pct.grid(row=1, column=1, sticky="w")
            small = tk.Label(c, text="", bg=CLASS_COL["-"], fg="white", font=("Segoe UI", 8), anchor="w")
            small.grid(row=2, column=1, sticky="w")
            bars = tk.Canvas(c, width=250, height=44, bg=CLASS_COL["-"], highlightthickness=0)
            bars.grid(row=3, column=0, columnspan=2, padx=8, pady=(0, 4), sticky="w")
            cards[(m, f)] = (c, icon, name, pct, small, bars)
        cards_fr.columnconfigure(i + 1, weight=1)
    cards_fr.columnconfigure(3, weight=1)
    verdict = tk.Label(live, text="", bg=COL["panel"], fg=COL["sub"], font=("Segoe UI", 10), anchor="w")
    verdict.pack(fill="x", padx=18)
    lab_fr = tk.Frame(live, bg=COL["panel"])
    lab_fr.pack(fill="x", padx=14, pady=4)
    tk.Label(lab_fr, text="What did you draw?", bg=COL["panel"], fg=COL["ink"], font=("Segoe UI", 10, "bold")).pack(side="left", padx=4)
    label_btns = {}
    for i, c in enumerate(CLASSES):
        b = tk.Button(lab_fr, text="%s %s  [%d]" % (GLYPH[c], c, i + 1), bg=CLASS_COL[c], fg="white", relief="flat", font=("Segoe UI", 10, "bold"),
                      padx=10, pady=3, command=lambda c=c: link.label(c))
        b.pack(side="left", padx=4)
        label_btns[c] = b
    tk.Label(lab_fr, text="(the networks' accuracy in the Six configurations tab comes from these labels)", bg=COL["panel"],
             fg=COL["sub"], font=("Segoe UI", 9)).pack(side="left", padx=10)
    fig = Figure(figsize=(8, 3.0), dpi=90)
    fig.patch.set_facecolor(COL["panel"])
    ax_a, ax_g = fig.add_subplot(211), fig.add_subplot(212)
    canvas = FigureCanvasTkAgg(fig, master=live)
    canvas.get_tk_widget().pack(fill="both", expand=True, padx=10, pady=(4, 8))

    # ---- table tabs
    def make_tree(parent, headers, widths=None):
        fr = tk.Frame(parent, bg=COL["panel"])
        fr.pack(fill="both", expand=True, padx=10, pady=10)
        tree = ttk.Treeview(fr, columns=list(range(len(headers))), show="headings", selectmode="browse")
        for i, h in enumerate(headers):
            tree.heading(i, text=h)
            tree.column(i, width=(widths[i] if widths else 110), anchor="center", stretch=True)
        tree.tag_configure("odd", background="#f1f5f9")
        tree.tag_configure("bad", foreground=COL["bad"])
        tree.tag_configure("good", foreground=COL["good"])
        sb = ttk.Scrollbar(fr, orient="vertical", command=tree.yview)
        tree.configure(yscrollcommand=sb.set)
        tree.pack(side="left", fill="both", expand=True)
        sb.pack(side="right", fill="y")
        return tree

    def fill(tree, head, rows, tagger=None):
        for i, h in enumerate(head):
            tree.heading(i, text=h)
        tree.delete(*tree.get_children())
        for k, r in enumerate(rows):
            tags = ["odd"] if k % 2 else []
            if tagger:
                t = tagger(r)
                if t:
                    tags.append(t)
            tree.insert("", "end", values=r, tags=tags)

    six_tree = make_tree(tabs["Six configurations"], six_table(link)[0], [60, 55, 110, 60, 80, 100, 35, 75, 85, 70, 70, 65, 65, 85, 115])
    six_tree.master.pack_configure(expand=False)
    six_tree.configure(height=7)
    agree_lbl = tk.Label(tabs["Six configurations"], text="CNN against SNN", bg=COL["panel"], fg=COL["ink"], font=("Segoe UI", 11, "bold"), anchor="w")
    agree_lbl.pack(fill="x", padx=14)
    agree_tree = make_tree(tabs["Six configurations"], agreement_table(link)[0], [120, 220, 120, 120])
    agree_tree.master.pack_configure(expand=False)
    agree_tree.configure(height=3)
    perf_tree = make_tree(tabs["Performance"], performance_table(link)[0], [360, 90, 90, 90, 80, 60])
    draw_tree = make_tree(tabs["Drawings"], drawings_table(link)[0], [50, 110] + [100] * 6 + [140])
    link_tree = make_tree(tabs["Link"], link_table(link)[0], [90, 100, 100, 90, 110, 90, 120, 120, 90])
    msg = tk.Text(tabs["Messages"], font=("Consolas", 10), bg=COL["panel"], relief="flat", state="disabled")
    msg.pack(fill="both", expand=True, padx=10, pady=10)

    status = tk.Label(root, anchor="w", font=("Segoe UI", 10), bg=COL["bg"], fg=COL["sub"], padx=14, pady=6)
    status.pack(fill="x")

    state = {"version": -1, "rec": None}

    def chip(name, text, ok=None):
        chips[name].config(text=text, bg="#27496d" if ok is None else "#1a7f37" if ok else "#cf222e")

    def draw_icon(cv, g):
        cv.delete("all")
        k = dict(outline="white", width=5, fill="")
        if g == "circle":
            cv.create_oval(8, 8, 56, 56, **k)
        elif g == "square":
            cv.create_rectangle(10, 10, 54, 54, **k)
        elif g == "triangle":
            cv.create_polygon(32, 8, 56, 54, 8, 54, outline="white", width=5, fill="")
        elif g == "stroke":
            cv.create_line(10, 54, 54, 10, fill="white", width=6, capstyle="round")
        elif g == "idle":
            cv.create_oval(8, 8, 56, 56, outline="white", width=4, dash=(3, 6))

    def mix(col, amount=0.55):
        r, g_, b = (int(col[i:i + 2], 16) for i in (1, 3, 5))
        return "#%02x%02x%02x" % tuple(int(v + (255 - v) * amount) for v in (r, g_, b))

    def draw_bars(cv, probs, g, col):
        cv.delete("all")
        if not probs:
            return
        for k, cl in enumerate(CLASSES):
            x = 4 + k * 49
            h = max(1, int(24 * probs[k]))
            cv.create_rectangle(x, 28 - h, x + 36, 28, fill="white" if cl == g else mix(col), outline="")
            cv.create_text(x + 18, 37, text="%s %.0f" % (GLYPH[cl], 100 * probs[k]), fill="white", font=("Segoe UI", 8))

    def redraw():
        i = link.info
        chip("link", source_name, True)
        chip("fw", "firmware: " + i.get("fw", "?") if i else "waiting for the board ...", True if i else None)
        chip("net", "network: " + i["net"] if "net" in i else "network: fixed by firmware")
        chip("auto", ("auto swap: " + ("on" if i["auto_swap"] == "1" else "off")) if "auto_swap" in i else "auto swap: n/a")
        chip("samples", "samples: " + ("sent" if i.get("send_samples") == "1" else "not sent") if i else "samples: ?")
        chip("led", "LEDs: " + i.get("led_filter", "?").upper() if i else "LEDs: ?")
        if state["version"] == link.version:
            return
        state["version"] = link.version
        last = link.latest_seq()
        d = link.drawings.get(last, {}) if last is not None else {}
        for c, (fr, icon, name, pct, small, bars) in cards.items():
            r = d.get(c)
            g = r["gesture"] if r else "-"
            col = CLASS_COL.get(g, CLASS_COL["-"])
            for w in (fr, icon, name, pct, small, bars):
                w.config(bg=col)
            name.config(text=g if r else "-")
            pct.config(text=("%.0f %% sure" % (100 * r["conf"])) if r else "")
            small.config(text=("best score %s" % max(r["scores"])) if r else "")
            draw_icon(icon, g)
            draw_bars(bars, r["probs"] if r else None, g, col)
        if d:
            lab = link.labels.get(last)
            ans = [r["gesture"] for r in d.values()]
            verdict.config(text="Drawing #%d: %s. %s" % (last, "all six answers agree" if len(set(ans)) == 1 else "the answers differ",
                           "You said: %s." % lab if lab else "Press 1-5 to say what you drew."))
        rec = link.rec
        if rec and rec is not state["rec"]:
            state["rec"] = rec
            t = [row[1] / 1e6 for row in rec["rows"]]
            for ax, cols, name in ((ax_a, (2, 3, 4), "accelerometer (counts)"), (ax_g, (5, 6, 7), "gyroscope (counts)")):
                ax.clear()
                for c in cols:
                    ax.plot(t, [row[c] for row in rec["rows"]], lw=1.0, label=CH[c - 2])
                ax.set_ylabel(name, fontsize=8)
                ax.legend(fontsize=7, loc="upper right", ncol=3)
                ax.grid(alpha=.25)
                ax.set_facecolor(COL["panel"])
            ax_g.set_xlabel("board time (s)", fontsize=8)
            fig.tight_layout()
            canvas.draw_idle()
        h, r = six_table(link); fill(six_tree, h, r)
        h, r = agreement_table(link); fill(agree_tree, h, r)
        h, r = performance_table(link); fill(perf_tree, h, r)
        h, r = drawings_table(link); fill(draw_tree, h, r, lambda row: "bad" if row[-1] == "NO" else None)
        h, r = link_table(link); fill(link_tree, h, r, lambda row: "bad" if row[-1] != "ok" else "good")
        msg.config(state="normal"); msg.delete("1.0", "end"); msg.insert("end", "\n".join(link.messages)); msg.see("end"); msg.config(state="disabled")
        n_ok = sum(r["ok"] for r in link.recordings)
        status.config(text="%s   |   recordings %d (%d without problems)   |   drawings %d   |   unreadable lines %d" % (
            link.messages[-1][10:] if link.messages else "waiting for the board ...", len(link.recordings), n_ok, len(link.order), link.bad_lines))

    def tick():
        try:
            for _ in range(5000):
                link.feed(q.get_nowait())
        except queue.Empty:
            pass
        redraw()
        if not stop.is_set():
            root.after(150, tick)

    def on_key(e):
        c = e.char
        if not c:
            return                                # Shift, Ctrl etc.
        if c in "sSnNaAfFdD?" and c and port_write:
            port_write(c.lower().encode() if c != "?" else b"?")
        elif c in "12345":
            link.label(CLASSES[int(c) - 1])
        elif c in "eE":
            export()
    root.bind("<Key>", on_key)
    root.protocol("WM_DELETE_WINDOW", lambda: (stop.set(), root.destroy()))
    tick()
    root.mainloop()


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--port"); ap.add_argument("--baud", type=int, default=921600)
    ap.add_argument("--replay"); ap.add_argument("--log", action="store_true")
    ap.add_argument("--headless", action="store_true", help="no window: parse, print the tables at the end")
    ap.add_argument("--export", help="with --headless: write the tables as Markdown to this file")
    a = ap.parse_args()
    if not a.port and not a.replay:
        sys.exit("give --port COM7 or --replay file")
    link, q, stop = Link(), queue.Queue(), threading.Event()
    logfile = None
    if a.log and a.port:
        os.makedirs(OUT, exist_ok=True)
        logfile = open(os.path.join(OUT, time.strftime("%Y%m%d_%H%M%S") + ".log"), "w")
    port_write = None
    if a.port:
        import serial
        ser = serial.Serial(a.port, a.baud, timeout=0.1)
        port_write = ser.write
        th = threading.Thread(target=serial_source, args=(ser, q, stop, logfile), daemon=True)
        source_name = "live " + a.port
    else:
        th = threading.Thread(target=replay_source, args=(a.replay, q, stop, 0 if a.headless else 0.002), daemon=True)
        source_name = "replay " + os.path.basename(a.replay)
    th.start()
    if a.headless:
        th.join()
        while not q.empty():
            link.feed(q.get())
        sys.stdout.reconfigure(encoding="utf-8")
        print(report_text(link))
        if a.export:
            open(a.export, "w", encoding="utf8").write("# Board view tables\n\n" + report_text(link, markdown=True) + "\n")
        return
    run_window(link, q, stop, port_write, source_name)


if __name__ == "__main__":
    main()
