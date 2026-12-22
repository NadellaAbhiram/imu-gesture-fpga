# UART protocol between the board and the PC

Link: Zynq PS UART over the board's USB (COM port), 921,600 baud, 8 data bits, no parity, 1 stop bit. Text, one message per line, lines end with `\r\n`.
Fields are separated by commas, `key=value` pairs where a line has many fields. The board never waits for the PC: it prints and goes on, the PC checks everything it receives.

## Board -> PC

| line | when | fields |
|---|---|---|
| `INFO,fw=<name>,[net=<CNN|SNN>,]sample_hz=104,led_filter=<raw|fir|iir>,send_samples=<0|1>` | at start and after a key | firmware (`cnn_live`, `snn_live`, `dfx_live`), sampling rate, which filter the LEDs show, whether samples are sent |
| `REC_START,0,live` | recording starts | |
| `REC_STOP,<n>` | recording ends (key `s` or after 5 s / 540 samples) | n = samples the board holds |
| `REC_DISCARD,<n> (too short)` | fewer than 52 samples (0.5 s) | nothing is classified |
| `REC_BEGIN,0,live,<n>` | only if sample sending is on | announces exactly n sample lines |
| `D,<seq>,<t_us>,<ax>,<ay>,<az>,<gx>,<gy>,<gz>` | n times | sequence number (0..n-1), board time in µs since start, six raw 16-bit sensor counts |
| `REC_END,<n>,<duration_us>,<timeouts>` | after the last D line | n again, duration measured by the board, number of sampling ticks where the FPGA did not deliver within 20 ms |
| `RESULT,seq=<k>,t_ms=<ms>,model=<CNN|SNN>,filter=<raw|fir|iir>,gesture=<idle|circle|square|triangle|stroke>,scores=<s0>;<s1>;<s2>;<s3>;<s4>` | after each recording, once per filter | the answer of the network in the FPGA and its five integer class scores |
| `TIME,seq=<k>,filter=<f>,weights_us=..,prep_us=..,input_us=..,<cnn_us|snn_us>=..,read_us=..` | after each RESULT | measured by the board's timer: weight load, preprocessing on the ARM, writing the input, the network in the PL, reading the result |
| `SPIKES,seq=<k>,filter=<f>,input=..,l1=..,l2=..,l3=..` | SNN firmware only | number of spikes in the input and in each of the three layers |
| `SWAP,to=<CNN|SNN>,total_us=..,stop_us=..,decouple_us=..,pcap_us=..,restart_us=..,wall_us=..` | DFX firmware (`dfx_live`) after key `n` | the network in the reconfigurable region was exchanged; times of the swap steps. `SWAP,to=..,failed` if shutdown or PCAP failed |
| `>>> #<k> raw: <g> FIR: <g> IIR: <g> (<n> samples)` | after the three answers | human-readable summary, ignored by programs |
| `warning: <n> samples missed` | when sample sending is off and the FPGA missed samples | |

## PC -> board

One byte per command, no line ending: `s` start / stop a recording, `n` swap the network (DFX firmware only), `f` next filter for the LEDs, `d` toggle sample sending, `?` print `INFO`.

## Framing and checks on the PC

- A line is accepted only if its tag is known and it has the expected number of fields; every number must parse. Anything else is counted as an unreadable line and never used (board view and recorder).
- A recording is accepted only if the number of `D` lines equals the `n` in `REC_BEGIN` and in `REC_END`, the sequence numbers are consecutive and the board timestamps strictly increase. Otherwise the recorder saves it as `*_BAD.csv`; the board view marks it `DAMAGED`.
- The recorder compares the board's duration with the host clock (`timer check`, within 3 %) and stores the board's counters in the CSV header: `missed_samples`, `max_gap_ms`, `measured_rate_hz`, `duration_us`.
- Boot text or any other line is ignored.

## Limits and what the board does when they are hit

| situation | behaviour |
|---|---|
| recording longer than 540 samples (5.2 s) | recording stops by itself at 540 |
| fewer than 52 samples | discarded (`REC_DISCARD`), no classification |
| FPGA does not deliver a sample within 20 ms | sample skipped, counted in `timeouts`, reported in `REC_END` |
| network does not finish within 100 ms | message `the CNN never finished` / `the SNN never finished`, no answer for that filter |
| samples lost or corrupted on the UART | detected on the PC as above |

## Programs

- `python/record_app.py`, `record_gestures.py`: recording and saving (with the checks above).
- `python/board_view.py`: shows the board's own answers, scores, times and samples; `--replay` plays back a saved log. It does not run any network. (`python/live_demo.py` is different: it runs the networks on the laptop from the samples the board sends.)
- `python/data_link_stats.py`: checks every recording for dropped or damaged samples, result in `link_stats.md`.
