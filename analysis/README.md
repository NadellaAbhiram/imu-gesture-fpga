# Analysis scripts

They use the recordings and weights in `training/` and write to `results/`. They need Python 3 with NumPy, SciPy,
Matplotlib and PyTorch. Run them from the repository root, for example `python analysis/evaluate_six.py`.

| Script | What it makes | In the report |
|---|---|---|
| `evaluate_six.py` | CNN and SNN with raw, FIR and IIR: accuracy, precision, recall, all six confusion matrices | Tables 13 to 15 |
| `filter_analysis.py` | FIR and IIR design: responses, delay, stability, fixed point against float, noise, distortion, traces | Fig. 4, Tables 7 and 8 |
| `robustness_tests.py` | accuracy with damaged recordings | Table 17 |
| `snn_tradeoff.py` | SNN encoding comparison from the saved training runs in `results/snn_v1/` | Table 10 |
