# Robustness: accuracy on the 50 live drawings of 2026-12-22 when the sample stream is damaged

Same preprocessing as the board; float versions of the board networks; 2 random repetitions per damage.

| damage | CNN raw | CNN fir | CNN iir | SNN raw | SNN fir | SNN iir |
|---|---|---|---|---|---|---|
| none (reference) | 98 % | 96 % | 98 % | 92 % | 96 % | 94 % |
| 1 % of samples lost | 98 % | 96 % | 97 % | 91 % | 95 % | 93 % |
| 5 % of samples lost | 96 % | 95 % | 95 % | 90 % | 93 % | 95 % |
| 20 % of samples lost | 94 % | 91 % | 92 % | 87 % | 90 % | 92 % |
| one block of 10 samples lost (0.1 s) | 98 % | 96 % | 98 % | 92 % | 96 % | 94 % |
| one block of 30 samples lost (0.3 s) | 98 % | 96 % | 98 % | 90 % | 94 % | 92 % |
| 3 % of samples repeated | 98 % | 98 % | 98 % | 91 % | 94 % | 94 % |
| 20 % of samples repeated | 99 % | 99 % | 97 % | 92 % | 97 % | 97 % |
| 1 % of samples = sensor limit (+32767) | 44 % | 60 % | 69 % | 87 % | 69 % | 77 % |
| 1 % of samples = zero row | 91 % | 96 % | 96 % | 91 % | 92 % | 94 % |
| 1 % of samples = random garbage | 43 % | 70 % | 69 % | 91 % | 73 % | 79 % |
| 5 % of samples = random garbage | 31 % | 35 % | 32 % | 43 % | 22 % | 24 % |
| noise 3x idle | 98 % | 97 % | 98 % | 92 % | 94 % | 95 % |
| noise 10x idle | 98 % | 96 % | 97 % | 91 % | 94 % | 95 % |
| recording cut after 60 % | 96 % | 94 % | 98 % | 90 % | 94 % | 94 % |
| recording cut after 40 % | 80 % | 72 % | 82 % | 70 % | 76 % | 74 % |
| 1 s of rest added in front | 98 % | 96 % | 98 % | 90 % | 96 % | 94 % |

## Extremes (no crash, an answer is always produced)

- 8 samples (shortest the board accepts): answers (IIR) CNN idle, SNN idle
- 540 samples (longest buffer): answers (IIR) CNN idle, SNN idle
- all zeros, 300 samples: answers (IIR) CNN idle, SNN idle
- all sensor limit +32767, 300 samples: answers (IIR) CNN idle, SNN idle
- alternating +32767 / -32768, 300 samples: answers (IIR) CNN idle, SNN idle
