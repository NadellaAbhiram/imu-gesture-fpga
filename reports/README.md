# Tool reports (Vivado and Vitis HLS 2026.1)

| Folder | Content |
|---|---|
| `vivado/<design>/synthesis/` | utilisation after synthesis and the synthesis log |
| `vivado/<design>/implementation*/` | DRC, methodology checks, timing summary, utilisation, power, I/O, clocks, control sets, bus skew, route status, implementation log |
| `vivado/dfx/` | one implementation per network, the two module syntheses and `pr_verify.txt` |
| `hls/<network>/synthesis/` | HLS synthesis reports: latency, loop timing and resource estimates |
| `hls/<network>/simulation/` | C simulation and C/RTL co-simulation results |

## Summary (all designs, 100 MHz)

| Design | Setup slack (WNS) | Hold slack (WHS) | Routing errors | DRC | Methodology |
|---|---|---|---|---|---|
| CNN | 2.109 ns | 0.042 ns | 0 | 24 warnings (DPIP-1, DPOP-2: DSP pipelining; PDRC-153: gated clock) | 12 warnings (TIMING-20), 1 advisory (LATCH-1) |
| SNN | 1.219 ns | 0.022 ns | 0 | 4 warnings (PDRC-153) | 12 warnings, 1 advisory |
| DFX with CNN | 0.843 ns | 0.017 ns | 0 | 24 warnings | 12 warnings, 1 advisory |
| DFX with SNN | 0.841 ns | 0.017 ns | 0 | 4 warnings | 12 warnings, 1 advisory |

No timing endpoint fails and neither check lists an error or critical warning. The methodology warnings
(TIMING-20: flip-flops without a clock constraint; LATCH-1: a latch) have not been fixed.

## Notes

- The Vivado reports come from the builds of the projects in this repository (17 December 2026).
- The HLS simulations were run with the first set of weights (8 and 13 December). The hardware is the same;
  the weights are loaded at run time.
- The power numbers are Vivado estimates; nothing was measured.
- Personal folder paths and the computer name were removed from the files.
