# SNN encoding trade-off (FIR)

| Encoding (tag) | seeds | val acc, split | test acc, split | test acc, unseen session | spike rate layer 1 / 2 / 3 (split) |
|---|---|---|---|---|---|
| sigma32+leak4 | 3 / 3 | 98.5 % | 93.7 % | 90.0 % | 15 % / 21 % / 31 % |
| direct | 3 / 3 | 98.5 % | 95.2 % | 86.0 % | 12 % / 16 % / 32 % |
| direct+leak4 | 3 / 3 | 97.8 % | 95.9 % | 86.7 % | 14 % / 21 % / 31 % |
| leak3 | 0 / 3 | - | - | 79.0 % | - |
| leak4 | 0 / 3 | - | - | 81.0 % | - |
| sigma16 | 3 / 3 | 97.0 % | 91.9 % | 82.0 % | 12 % / 14 % / 30 % |
| sigma32 | 3 / 3 | 98.9 % | 92.6 % | 87.3 % | 11 % / 15 % / 31 % |
| sigma64 | 3 / 3 | 98.5 % | 93.3 % | 87.7 % | 8 % / 15 % / 31 % |
| theta25 | 0 / 3 | - | - | 75.7 % | - |
| theta50 | 0 / 3 | - | - | 78.3 % | - |

seeds = runs in the split / unseen-session folder. All rows use the FIR filter, 416 time steps (4 s at 104 Hz).
Tags: delta = threshold crossing; direct = the filtered signal enters as a current; sigmaNN = sigma-delta encoder with step NN; leakK = membrane leak shift K; thetaX = firing threshold X. The encoding used in the final design is sigma32+leak4.
Disclosure: sigma32+leak4 was chosen from the unseen-pilot-session column (and a later check on the split), not from validation accuracy alone, so its unseen-session number is optimistic.
