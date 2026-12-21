# P4.01 — MATLAB Practice

MATLAB learning milestone for SmartBench V1, a DC power monitoring and analysis system.

## Scope

Completed the eight-part MATLAB practice: fundamentals, vectors and matrices, electrical calculations, visualization, tables and CSV, descriptive statistics, scripts and functions, and measurement error analysis. This exercise uses **five simulated samples**, not measurements from physical hardware.

## Run

Tested by the project author in MATLAB R2026b Update 3. The practice uses `range`, tested with Statistics and Machine Learning Toolbox installed.

1. Open this directory as the MATLAB Current Folder.
2. Run `SmartBench_analysis.m`.
3. Inspect the Command Window, two figures (four electrical plots and three signed-error plots), and the three generated CSV files. Running the script overwrites those three result files.

The input is `SmartBench_simulated.csv`. The script reads time (s), voltage (V), and current (A), and recomputes power (W) and resistance (ohms). Reference values for this exercise are 5 V, 0.1 A and 0.5 W. Errors are measured relative to those nominal simulated values.

## Files

| File | Purpose |
| --- | --- |
| `SmartBench_analysis.m` | Complete analysis script |
| `calculateElectrical.m` | Computes power and resistance |
| `calculateCurrent.m` | Standalone Ohm's-law function from the practice |
| `calculateError.m` | Signed, absolute and percentage errors; MAE, RMSE and bias |
| `SmartBench_simulated.csv` | Simulated input |
| `SmartBench_analyzed.csv` | Per-sample electrical quantities |
| `SmartBench_statistics.csv` | Mean, min, max, range and sample standard deviation |
| `SmartBench_error_summary.csv` | Error summary relative to nominal references |

## Example results (simulation only)

| Quantity | Reference | MAE | RMSE | Bias | Max absolute error (%) |
| --- | ---: | ---: | ---: | ---: | ---: |
| Voltage (V) | 5 | 0.012 | 0.014142 | 0 | 0.4 |
| Current (A) | 0.1 | 0.0014 | 0.001732 | 0.001 | 3.0 |
| Power (W) | 0.5 | 0.006604 | 0.008791 | 0.005 | 3.412 |

The project author ran the script, checked both figures, and reopened the generated CSV files. These results validate the workflow on the example data, not sensor accuracy.

## Visualization examples (simulation only)

### Electrical analysis

Voltage, current, power, and resistance versus time for the five simulated samples.

![SmartBench electrical analysis: voltage, current, power, and resistance versus time](figures/SmartBench_Electrical_Analysis.png)

### Measurement error analysis

Signed voltage, current, and power errors relative to the nominal reference values. The red dashed lines mark zero error.

![SmartBench signed voltage, current, and power error plots](figures/SmartBench_Error_Summary.png)

## Limitations and next steps

- Zero current in resistance calculations and zero reference values in percentage error calculations are not yet handled.
- Input validation, missing samples, timestamps, and energy integration are future work.
- P4.02 will use real prototype CSV data and independent measurements; physical sensor performance has not been validated.

