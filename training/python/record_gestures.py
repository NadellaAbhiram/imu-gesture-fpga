r"""
record_gestures.py  -  laptop side of the gesture recording (final project).

Reads the text that record_main.c sends over the UART and saves ONE CSV FILE PER RECORDING:
    data/raw/<user>_s<session>_<shape>_<nnn>.csv

Usage
    python record_gestures.py --user abhiram --session 1                 (board on COM7)
    python record_gestures.py --user abhiram --session 1 --port COM5
    python record_gestures.py --user test --replay some_board_output.txt   (no board, used for testing)

Keys while it runs (click the terminal first)
    s  start / stop a recording        n  next shape        x  mark the LAST recording as bad
    q  quit
(the board buttons do the same: BTN0 start/stop, BTN1 next shape)

Install once:  python -m pip install pyserial
Close the Vitis serial terminal first: only one program can own the COM port.
"""
import argparse
import os
import sys
import time

BAUD = 921600   # must match the PS UART0 baud in the Vivado block design (set to 921600)
SETTINGS = [
    "sensor: LSM6DSO32 on the PYNQ-Z2 Pmod, read through the FPGA (SPI) and the PS",
    "units: raw 16-bit sensor counts",
    "accel_scale: 0.122 mg per count (range +-4 g)",
    "gyro_scale: 8.75 mdps per count (range +-250 dps)",
    "sensor_rate_hz: 104",
    "t_us: microseconds since the start of the recording (A9 global timer)",
]


def parse_args():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--user", required=True, help="who is drawing (used in the file names)")
    p.add_argument("--session", type=int, default=1, help="session number (default 1)")
    p.add_argument("--port", default="COM7")
    p.add_argument("--baud", type=int, default=BAUD)
    p.add_argument("--out", default=os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "data", "raw"))
    p.add_argument("--replay", help="read the board output from this text file instead of a serial port")
    return p.parse_args()


def next_rep(out_dir, user, session, shape):
    prefix = "%s_s%d_%s_" % (user, session, shape)
    best = 0
    for f in os.listdir(out_dir):
        if f.startswith(prefix):
            tail = f[len(prefix):].split(".")[0].split("_")[0]
            if tail.isdigit():
                best = max(best, int(tail))
    return best + 1


class Recorder:
    """Turns the board's text lines into files. Feed it one line at a time with feed()."""

    def __init__(self, out_dir, user, session):
        self.out_dir, self.user, self.session = out_dir, user, session
        os.makedirs(out_dir, exist_ok=True)
        self.cur = None            # recording being received
        self.start_host = None     # host time of REC_START
        self.stop_host = None      # host time of REC_STOP
        self.last_file = None
        self.counts = {}
        self.timer_hz = None

    def feed(self, line, now=None):
        now = time.time() if now is None else now
        line = line.strip()
        if not line:
            return
        f = line.split(",")
        tag = f[0]
        if tag == "INFO":
            print("board:", line)
            for item in f[1:]:
                if item.startswith("gt_hz="):
                    self.timer_hz = int(item[6:])
        elif tag == "CLASS":
            print("shape ->", f[2] if len(f) > 2 else line)
        elif tag == "REC_START":
            self.start_host = now
            print("recording %s ... (press the button or s to stop)" % (f[2] if len(f) > 2 else ""))
        elif tag == "REC_STOP":
            self.stop_host = now
            print("stopped, %s samples, receiving ..." % (f[1] if len(f) > 1 else "?"))
        elif tag == "REC_DISCARD":
            print("too short (%s samples), discarded by the board" % (f[1] if len(f) > 1 else "?"))
        elif tag == "REC_BEGIN" and len(f) >= 4:
            self.cur = {"class": f[2], "n": int(f[3]), "rows": []}
        elif tag == "D" and self.cur is not None and len(f) == 9:
            try:
                self.cur["rows"].append([int(x) for x in f[1:]])
            except ValueError:
                self.cur.setdefault("bad_lines", 0)
                self.cur["bad_lines"] += 1
        elif tag == "REC_END" and self.cur is not None and len(f) >= 4:
            self._finish(int(f[1]), int(f[2]), int(f[3]))
        # any other text (boot messages etc.) is ignored

    def _finish(self, n_end, dur_us, timeouts):
        c, self.cur = self.cur, None
        rows = c["rows"]
        problems = []
        fatal = False                      # data damaged on the way: the file is saved as *_BAD.csv
        if len(rows) != c["n"] or n_end != c["n"]:
            problems.append("expected %d samples, got %d" % (c["n"], len(rows)))
            fatal = True
        if c.get("bad_lines"):
            problems.append("%d unreadable lines" % c["bad_lines"])
            fatal = True
        t = [r[1] for r in rows]
        gaps = [b - a for a, b in zip(t, t[1:])]
        if gaps and min(gaps) <= 0:
            problems.append("timestamps not increasing")
            fatal = True
        if timeouts:
            problems.append("%d samples missed (FPGA timeout)" % timeouts)
        rate = (len(rows) - 1) / ((t[-1] - t[0]) / 1e6) if len(t) > 1 and t[-1] > t[0] else 0.0
        max_gap_ms = max(gaps) / 1000.0 if gaps else 0.0
        if problems:
            print("  WARNING:", "; ".join(problems))

        # timer check: real time between REC_START and REC_STOP versus the board's own duration
        if self.start_host is not None and self.stop_host is not None and dur_us > 0:
            ratio = (self.stop_host - self.start_host) / (dur_us / 1e6)
            note = "" if abs(ratio - 1) < 0.03 else "  <-- timer frequency or timing is off, check gt_hz"
            print("  timer check (host time / board time): %.3f%s" % (ratio, note))

        shape = c["class"]
        rep = next_rep(self.out_dir, self.user, self.session, shape)
        name = "%s_s%d_%s_%03d%s.csv" % (self.user, self.session, shape, rep, "_BAD" if fatal else "")
        path = os.path.join(self.out_dir, name)
        with open(path, "w", newline="") as fh:
            fh.write("# user: %s\n# session: %d\n# shape: %s\n# repetition: %d\n" % (self.user, self.session, shape, rep))
            for s in SETTINGS:
                fh.write("# %s\n" % s)
            fh.write("# samples: %d\n# duration_us: %d\n# measured_rate_hz: %.2f\n# max_gap_ms: %.1f\n# missed_samples: %d\n"
                     % (len(rows), dur_us, rate, max_gap_ms, timeouts))
            fh.write("# recorded: %s\n" % time.strftime("%Y-%m-%d %H:%M:%S"))
            fh.write("seq,t_us,ax,ay,az,gx,gy,gz\n")
            for r in rows:
                fh.write(",".join(str(x) for x in r) + "\n")
        self.last_file = path
        self.counts[shape] = self.counts.get(shape, 0) + 1
        print("  saved %s  (%d samples, %.1f Hz, longest gap %.1f ms)" % (name, len(rows), rate, max_gap_ms))
        print("  counts this run:", ", ".join("%s %d" % kv for kv in sorted(self.counts.items())))

    def mark_last_bad(self):
        if not self.last_file or not os.path.exists(self.last_file):
            print("nothing to mark")
            return
        new = self.last_file[:-4] + "_BAD.csv"
        os.replace(self.last_file, new)
        print("marked as bad:", os.path.basename(new))
        self.last_file = None


def run_serial(args, rec):
    try:
        import serial
    except ImportError:
        sys.exit("pyserial is missing. Install it with:  python -m pip install pyserial")
    try:
        import msvcrt
    except ImportError:
        msvcrt = None
    ser = serial.Serial(args.port, args.baud, timeout=0.05)
    print("connected to %s. Keys: s start/stop, n next shape, x mark last as bad, q quit" % args.port)
    ser.write(b"?")
    buf = b""
    while True:
        if msvcrt and msvcrt.kbhit():
            k = msvcrt.getwch().lower()
            if k in ("s", "n"):
                ser.write(k.encode())
            elif k == "x":
                rec.mark_last_bad()
            elif k == "q":
                break
        buf += ser.read(4096)
        while b"\n" in buf:
            line, buf = buf.split(b"\n", 1)
            rec.feed(line.decode("ascii", "replace"))
    ser.close()


def run_replay(args, rec):
    with open(args.replay, "r", errors="replace") as fh:
        for line in fh:
            rec.feed(line, now=time.time())


def main():
    args = parse_args()
    rec = Recorder(os.path.normpath(args.out), args.user, args.session)
    if args.replay:
        run_replay(args, rec)
    else:
        run_serial(args, rec)


if __name__ == "__main__":
    main()
