r"""
record_app.py  -  simple window for recording gestures (final project).

Click a shape, click START, draw, click STOP. No terminal needed while recording.
It uses the same board firmware (record_main.c) and the same file format as record_gestures.py:
    data/raw/<user>_s<session>_<shape>_<nnn>.csv

Run
    python record_app.py                     (board on COM7, change the port in the window)
    python record_app.py --demo              (fake board, writes to data/demo, to try the window)

Keys:  space = start / stop     1..5 = idle, circle, square, triangle, stroke
(do not use the board buttons; start and stop from the laptop so the board stays still)

Install once:  python -m pip install pyserial
Close the Vitis serial terminal first: only one program can own the COM port.
"""
import argparse
import math
import os
import queue
import re
import sys
import threading
import time
import tkinter as tk

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from record_gestures import Recorder, BAUD          # noqa: E402  (parser + CSV writer, unchanged)

SHAPES = ["idle", "circle", "square", "triangle", "stroke"]     # same order as the firmware
HINTS = {
    "idle":     "IDLE: rest the hand on the table and keep it still.",
    "circle":   "CIRCLE: one loop. Vary start, direction, size and speed. Do not twist the board.",
    "square":   "SQUARE: four sides, close it. Vary start, direction, size and speed. No twisting.",
    "triangle": "TRIANGLE: three sides, close it. Vary start, direction, size and speed. No twisting.",
    "stroke":   "STROKE: one straight line, one way only, in any direction. Vary length and speed.",
}
MAX_SEC = 5.0          # automatic stop
TARGET = 300           # recordings wanted per shape (all users together)
FILE_RE = re.compile(r"^(?P<user>.+)_s(?P<sess>\d+)_(?P<shape>[a-z]+)_(?P<rep>\d+)(?P<bad>_BAD)?\.csv$")

GREEN, RED, GREY, BLUE = "#2e9e4f", "#d03a3a", "#9a9a9a", "#2b6cb0"


def count_files(out_dir):
    total = {s: 0 for s in SHAPES}
    if os.path.isdir(out_dir):
        for f in os.listdir(out_dir):
            m = FILE_RE.match(f)
            if m and not m.group("bad") and m.group("shape") in total:
                total[m.group("shape")] += 1
    return total


class QueueWriter:
    """Catches the print() output of Recorder and hands it to the window."""
    def __init__(self, q):
        self.q = q

    def write(self, s):
        if s.strip():
            self.q.put(("log", s.rstrip()))

    def flush(self):
        pass


class FakeSerial:
    """A pretend board for --demo: same text protocol as record_main.c."""
    def __init__(self):
        self.out = queue.Queue()
        self.cls, self.rec, self.t0 = 0, False, 0.0
        self._info()

    def _info(self):
        self.out.put(b"INFO,fw=record_v2,sample_hz=104,gt_hz=325000000,hw=0\r\n")
        self.out.put(("CLASS,%d,%s\r\n" % (self.cls, SHAPES[self.cls])).encode())

    def write(self, data):
        for ch in data.decode():
            if ch == "?":
                self._info()
            elif ch == "n" and not self.rec:
                self.cls = (self.cls + 1) % len(SHAPES)
                self.out.put(("CLASS,%d,%s\r\n" % (self.cls, SHAPES[self.cls])).encode())
            elif ch == "s":
                if not self.rec:
                    self.rec, self.t0 = True, time.time()
                    self.out.put(("REC_START,%d,%s\r\n" % (self.cls, SHAPES[self.cls])).encode())
                else:
                    self.rec = False
                    dur = time.time() - self.t0
                    n = int(dur * 104)
                    self.out.put(("REC_STOP,%d\r\n" % n).encode())
                    if n < 52:
                        self.out.put(("REC_DISCARD,%d\r\n" % n).encode())
                        continue
                    lines = ["REC_BEGIN,%d,%s,%d\r\n" % (self.cls, SHAPES[self.cls], n)]
                    for i in range(n):
                        ph = 2 * math.pi * i / 104.0
                        v = [int(800 * math.sin(ph)), int(800 * math.cos(ph)), 8200,
                             int(50 * math.sin(2 * ph)), 0, int(300 * math.sin(ph))]
                        lines.append("D,%d,%d,%s\r\n" % (i, int(i * 1e6 / 104), ",".join(str(x) for x in v)))
                    lines.append("REC_END,%d,%d,0\r\n" % (n, int(dur * 1e6)))
                    self.out.put("".join(lines).encode())

    def read(self, size=4096):
        out = b""
        try:
            out = self.out.get(timeout=0.05)
            while True:
                out += self.out.get_nowait()
        except queue.Empty:
            pass
        return out

    def close(self):
        pass


class App:
    def __init__(self, root, args):
        self.root, self.args = root, args
        self.out_dir = os.path.normpath(args.out)
        self.q = queue.Queue()
        self.ser = None
        self.rec = None
        self.running = False
        self.state = "disconnected"     # disconnected | idle | starting | recording | receiving
        self.selected = "circle"
        self.board_class = None
        self.t_start = 0.0
        self.last_saved = None
        self.switch_until = 0.0
        self.counts = count_files(self.out_dir)
        self._build()
        self.refresh_ui()
        self.root.after(30, self.pump)

    # ------------------------------------------------------------ window
    def _build(self):
        r = self.root
        r.title("Gesture recorder")
        r.geometry("820x660")
        top = tk.Frame(r)
        top.pack(fill="x", padx=12, pady=(10, 4))
        tk.Label(top, text="User").pack(side="left")
        self.user_var = tk.StringVar(value=self.args.user)
        tk.Entry(top, textvariable=self.user_var, width=12).pack(side="left", padx=(4, 12))
        tk.Label(top, text="Session").pack(side="left")
        self.sess_var = tk.StringVar(value=str(self.args.session))
        tk.Entry(top, textvariable=self.sess_var, width=4).pack(side="left", padx=(4, 12))
        tk.Label(top, text="Port").pack(side="left")
        self.port_var = tk.StringVar(value=self.args.port)
        tk.Entry(top, textvariable=self.port_var, width=8).pack(side="left", padx=(4, 12))
        self.conn_btn = tk.Button(top, text="Connect", width=12, takefocus=0, command=self.on_connect)
        self.conn_btn.pack(side="left")
        self.conn_lbl = tk.Label(top, text="not connected", fg=GREY)
        self.conn_lbl.pack(side="left", padx=10)

        row = tk.Frame(r)
        row.pack(fill="x", padx=12, pady=8)
        self.shape_btns = {}
        for i, s in enumerate(SHAPES):
            b = tk.Button(row, text=s, width=11, height=3, font=("Segoe UI", 11, "bold"), takefocus=0,
                          command=lambda s=s: self.select(s))
            b.grid(row=0, column=i, padx=4)
            self.shape_btns[s] = b
        self.hint = tk.Label(r, text="", font=("Segoe UI", 13), wraplength=780, justify="left")
        self.hint.pack(fill="x", padx=14, pady=(2, 6))

        self.go_btn = tk.Button(r, text="START  (space)", font=("Segoe UI", 22, "bold"), height=2,
                                fg="white", takefocus=0, command=self.on_start_stop)
        self.go_btn.pack(fill="x", padx=14, pady=6)

        self.bar = tk.Canvas(r, height=26, bg="#e6e6e6", highlightthickness=0)
        self.bar.pack(fill="x", padx=14)
        self.bar_fill = self.bar.create_rectangle(0, 0, 0, 26, fill=RED, width=0)
        self.time_lbl = tk.Label(r, text="0.0 s / %.0f s" % MAX_SEC, font=("Segoe UI", 12))
        self.time_lbl.pack()
        self.status = tk.Label(r, text="", font=("Segoe UI", 12, "bold"), fg=BLUE)
        self.status.pack(pady=(2, 4))

        mid = tk.Frame(r)
        mid.pack(fill="x", padx=14)
        self.bad_btn = tk.Button(mid, text="Mark last recording as bad (x)", takefocus=0, command=self.on_bad)
        self.bad_btn.pack(side="left")
        self.log = tk.Text(r, height=9, state="disabled", font=("Consolas", 9), bg="#f6f6f6")
        self.log.pack(fill="both", expand=True, padx=14, pady=(8, 12))

        r.bind_all("<space>", lambda e: self._key(self.on_start_stop))
        r.bind_all("x", lambda e: self._key(self.on_bad))
        for i, s in enumerate(SHAPES):
            r.bind_all(str(i + 1), lambda e, s=s: self._key(lambda: self.select(s)))
        r.protocol("WM_DELETE_WINDOW", self.on_close)

    def _key(self, fn):
        if isinstance(self.root.focus_get(), tk.Entry):
            return                                    # typing a name, not a command
        fn()

    def refresh_ui(self):
        connected = self.state != "disconnected"
        busy = self.state in ("starting", "recording", "receiving")
        for s, b in self.shape_btns.items():
            b.config(text="%s\n%d / %d" % (s, self.counts[s], TARGET),
                     bg=BLUE if s == self.selected else "#e8e8e8",
                     fg="white" if s == self.selected else "black",
                     state="disabled" if (busy or not connected) else "normal")
        self.hint.config(text=HINTS[self.selected])
        ready = connected and self.board_class == self.selected
        if self.state == "recording":
            self.go_btn.config(text="STOP  (space)", bg=RED, state="normal")
        elif self.state == "idle" and ready:
            self.go_btn.config(text="START  (space)", bg=GREEN, state="normal")
        else:
            txt = {"disconnected": "Connect the board first", "starting": "Starting ...",
                   "receiving": "Receiving data ..."}.get(self.state, "Switching shape ...")
            self.go_btn.config(text=txt, bg=GREY, state="disabled")
        self.bad_btn.config(state="normal" if (self.rec and self.rec.last_file and not busy) else "disabled")
        self.conn_btn.config(text="Disconnect" if connected else "Connect")

    def say(self, text, color=BLUE):
        self.status.config(text=text, fg=color)

    def add_log(self, s):
        self.log.config(state="normal")
        self.log.insert("end", s + "\n")
        self.log.yview_moveto(1.0)
        self.log.config(state="disabled")

    # ------------------------------------------------------------ connection
    def on_connect(self):
        if self.state != "disconnected":
            self.disconnect()
            return
        user = re.sub(r"[^A-Za-z0-9-]", "-", self.user_var.get().strip())
        if not user:
            self.say("Type a user name first", RED)
            return
        try:
            session = int(self.sess_var.get())
        except ValueError:
            self.say("Session must be a number", RED)
            return
        try:
            if self.args.demo:
                self.ser = FakeSerial()
            else:
                import serial
                self.ser = serial.Serial(self.port_var.get().strip(), BAUD, timeout=0.05)
        except ImportError:
            self.say("pyserial missing: python -m pip install pyserial", RED)
            return
        except Exception as e:                       # noqa: BLE001  (port busy, wrong name ...)
            self.say("Cannot open the port: %s" % e, RED)
            return
        sys.stdout = QueueWriter(self.q)
        self.rec = Recorder(self.out_dir, user, session)
        self.running = True
        threading.Thread(target=self.reader, daemon=True).start()
        self.ser.write(b"?")
        self.state = "idle"
        self.board_class = None
        self.conn_lbl.config(text="connected" + (" (demo)" if self.args.demo else " to " + self.port_var.get()), fg=GREEN)
        self.say("Connected. Waiting for the board ...")
        self.root.focus_set()
        self.refresh_ui()

    def disconnect(self):
        self.running = False
        try:
            self.ser.close()
        except Exception:                            # noqa: BLE001
            pass
        sys.stdout = sys.__stdout__
        self.state, self.board_class = "disconnected", None
        self.switch_until = 0.0
        self.conn_lbl.config(text="not connected", fg=GREY)
        self.say("")
        self.refresh_ui()

    def on_close(self):
        if self.state == "recording":
            self.ser.write(b"s")
        self.disconnect()
        self.root.destroy()

    # ------------------------------------------------------------ board reader (own thread)
    def reader(self):
        buf = b""
        while self.running:
            try:
                data = self.ser.read(4096)
            except Exception as e:                   # noqa: BLE001
                self.q.put(("error", str(e)))
                return
            buf += data
            while b"\n" in buf:
                line, buf = buf.split(b"\n", 1)
                text = line.decode("ascii", "replace").strip()
                if not text:
                    continue
                self.rec.feed(text)                  # saves the CSV on REC_END
                tag = text.split(",")[0]
                if tag == "CLASS":
                    parts = text.split(",")
                    if len(parts) > 2:
                        self.q.put(("class", parts[2]))
                elif tag == "REC_START":
                    self.q.put(("rec_start", None))
                elif tag in ("REC_END", "REC_DISCARD"):
                    self.q.put(("rec_done", tag))

    def pump(self):
        try:
            while True:
                kind, val = self.q.get_nowait()
                if kind == "log":
                    self.add_log(val)
                elif kind == "error":
                    self.say("Board connection lost: %s" % val, RED)
                    self.disconnect()
                elif kind == "class":
                    self.board_class = val
                    if self.state == "idle" and val != self.selected:
                        self.sync_shape()
                    elif self.state == "idle":
                        self.say("Ready: %s" % self.selected)
                    self.refresh_ui()
                elif kind == "rec_start":
                    self.state = "recording"
                    self.t_start = time.time()
                    self.say("Recording %s ... draw now" % self.selected, RED)
                    self.tick()
                    self.refresh_ui()
                elif kind == "rec_done":
                    self.on_done(val)
        except queue.Empty:
            pass
        self.root.after(30, self.pump)

    # ------------------------------------------------------------ actions
    def sync_shape(self):
        """Make the board's current shape equal to the selected one (the board can only step to the next shape)."""
        if self.board_class not in SHAPES:
            return
        if time.time() < self.switch_until:
            return                                    # a shape change is already on its way
        k = (SHAPES.index(self.selected) - SHAPES.index(self.board_class)) % len(SHAPES)
        if k:
            self.switch_until = time.time() + 0.4
            self.ser.write(b"n" * k)
            self.say("Switching shape ...")
            self.root.after(700, self.check_switch)

    def check_switch(self):
        """If the board still shows another shape after a change, try once more."""
        if self.state == "idle" and self.board_class != self.selected:
            self.switch_until = 0.0
            self.sync_shape()
            self.refresh_ui()

    def select(self, shape):
        if self.state != "idle":
            return
        self.selected = shape
        if self.board_class != shape:
            self.sync_shape()
        else:
            self.say("Ready: %s" % shape)
        self.refresh_ui()

    def on_start_stop(self):
        if self.state == "idle" and self.board_class == self.selected:
            user = re.sub(r"[^A-Za-z0-9-]", "-", self.user_var.get().strip())
            try:
                session = int(self.sess_var.get())
            except ValueError:
                self.say("Session must be a number", RED)
                return
            if not user:
                self.say("Type a user name first", RED)
                return
            self.rec.user, self.rec.session = user, session
            self.last_saved = self.rec.last_file
            self.state = "starting"
            self.ser.write(b"s")
            self.root.after(2500, self.start_timeout)
            self.refresh_ui()
        elif self.state == "recording":
            self.stop()

    def start_timeout(self):
        if self.state == "starting":
            self.state = "idle"
            self.say("The board did not answer. Is the firmware running?", RED)
            self.refresh_ui()

    def stop(self):
        self.state = "receiving"
        self.ser.write(b"s")
        self.bar.coords(self.bar_fill, 0, 0, 0, 26)
        self.say("Stopped. Receiving data ...")
        self.refresh_ui()

    def tick(self):
        if self.state != "recording":
            return
        el = time.time() - self.t_start
        self.time_lbl.config(text="%.1f s / %.0f s" % (min(el, MAX_SEC), MAX_SEC))
        w = max(self.bar.winfo_width(), 1)
        self.bar.coords(self.bar_fill, 0, 0, w * min(el / MAX_SEC, 1.0), 26)
        if el >= MAX_SEC:
            self.stop()                               # automatic stop at the time limit
            return
        self.root.after(50, self.tick)

    def on_done(self, tag):
        self.state = "idle"
        self.time_lbl.config(text="0.0 s / %.0f s" % MAX_SEC)
        self.bar.coords(self.bar_fill, 0, 0, 0, 26)
        self.counts = count_files(self.out_dir)
        if tag == "REC_END" and self.rec.last_file and self.rec.last_file != self.last_saved:
            name = os.path.basename(self.rec.last_file)
            bad = name.endswith("_BAD.csv")
            self.say(("Saved with errors (_BAD): " if bad else "Saved: ") + name, RED if bad else GREEN)
        else:
            self.say("Too short, not saved. Try again.", RED)
        self.refresh_ui()

    def on_bad(self):
        if self.rec and self.rec.last_file and self.state == "idle":
            self.rec.mark_last_bad()
            self.counts = count_files(self.out_dir)
            self.say("Last recording marked as bad", RED)
            self.refresh_ui()


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--user", default="abhiram")
    p.add_argument("--session", type=int, default=1)
    p.add_argument("--port", default="COM7")
    p.add_argument("--demo", action="store_true", help="fake board, writes to data/demo")
    p.add_argument("--out", default=None)
    args = p.parse_args()
    if args.out is None:
        args.out = os.path.join(here, "..", "data", "demo" if args.demo else "raw")
    root = tk.Tk()
    App(root, args)
    root.mainloop()


if __name__ == "__main__":
    main()
