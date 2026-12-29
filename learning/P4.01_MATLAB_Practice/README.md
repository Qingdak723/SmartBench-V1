# P4.01 — MATLAB Data Analysis Practice

*Electrical Measurement Processing & Error Analysis for SmartBench V1*

![Status](https://img.shields.io/badge/Status-Completed-2F81F7?style=flat-square)
![Platform](https://img.shields.io/badge/Platform-MATLAB-475569?style=flat-square)
![Data](https://img.shields.io/badge/Data-Simulated-E84A27?style=flat-square)

During this milestone, I developed a MATLAB workflow for processing electrical data, performing electrical calculations, visualizing results, and evaluating measurement errors.

This workflow provides an initial foundation for analyzing real measurement data collected by SmartBench V1 during later development stages.

> [!NOTE]
> **Validation scope:** MATLAB script execution and analysis using five simulated measurement samples.
>
> Physical sensor accuracy and system measurement performance remain unverified.

## Development Objective

Before starting this milestone, I had never used MATLAB and had very little understanding of what it could be used for.

I wanted to explore MATLAB's capabilities while preparing a data analysis workflow for SmartBench. I started with basic operations and gradually progressed to vector and matrix calculations, CSV processing, data visualization, reusable functions, and measurement error analysis.

By working with simulated electrical data, I aimed to develop a foundation for analyzing real measurements once the SmartBench hardware becomes available.

## Development Environment

| Item | Configuration |
| :--- | :--- |
| Software | MATLAB R2026b Update 3 |
| Toolbox installed during testing | Statistics and Machine Learning Toolbox |
| Input format | CSV |
| Dataset | Five simulated measurement samples |

I tested the analysis script with Statistics and Machine Learning Toolbox installed. The current implementation uses `range()` to calculate the range of the data.

See the [Development Environment](../../docs/environment.md) for the complete software configuration.

<sub>*Execution without the installed toolbox has not been independently verified.*</sub>

## Project Files

| File | Purpose |
| :--- | :--- |
| [SmartBench_analysis.m](SmartBench_analysis.m) | Main analysis script |
| [calculateElectrical.m](calculateElectrical.m) | Power and resistance calculations |
| [calculateCurrent.m](calculateCurrent.m) | Standalone Ohm's law calculation |
| [calculateError.m](calculateError.m) | Signed, absolute, and percentage errors; MAE, RMSE, and bias |
| [SmartBench_simulated.csv](SmartBench_simulated.csv) | Simulated input data |
| [SmartBench_analyzed.csv](SmartBench_analyzed.csv) | Calculated electrical quantities for each sample |
| [SmartBench_statistics.csv](SmartBench_statistics.csv) | Descriptive statistics |
| [SmartBench_error_summary.csv](SmartBench_error_summary.csv) | Error summary relative to nominal reference values |

### Quick Start

1. Open this directory as the MATLAB Current Folder.
2. Run `SmartBench_analysis.m`.
3. Review the Command Window, the two generated figures, and the three exported CSV files.

The script reads time, voltage, and current from `SmartBench_simulated.csv` and recomputes power and resistance. The analysis produces four electrical plots and three signed-error plots.

<sub>*Running the script overwrites the three generated CSV result files.*</sub>

## Development Process

### 1. Electrical Calculations

I started with basic MATLAB operations, vectors, and element-wise calculations to process voltage and current data. I learned how MATLAB can apply calculations across an entire dataset using operators such as `.*` and `./`.

Using these operations, I calculated power and resistance for each sample:

- **Power:** P = V × I
- **Resistance:** R = V / I

I also organized electrical calculations into reusable functions and practiced applying Ohm's law through a standalone function.

### 2. Data Processing & Statistics

I organized the simulated measurements into tables, practiced reading and exporting CSV files, and calculated descriptive statistics to examine variations in the data.

The statistical analysis includes:

- Mean
- Minimum and maximum
- Range
- Sample standard deviation

This exercise helped me understand how multiple measurements can be processed together and summarized in a structured format for later experiments.

### 3. Data Visualization

I created plots to visualize voltage, current, power, and resistance over time. This helped me see how numerical data can be presented visually and used to examine changes in electrical quantities.

![SmartBench electrical analysis: voltage, current, power, and resistance versus time](figures/SmartBench_Electrical_Analysis.png)

<sub>*Electrical quantities calculated from five simulated measurement samples and visualized in MATLAB.*</sub>

### 4. Measurement Error Analysis

I developed a separate function to calculate measurement errors relative to predefined reference values.

The analysis includes:

- Signed error
- Absolute error
- Percentage error
- Mean absolute error (MAE)
- Root mean square error (RMSE)
- Bias

![SmartBench signed voltage, current, and power error plots](figures/SmartBench_Error_Summary.png)

<sub>*Signed voltage, current, and power errors relative to nominal simulated reference values. Red dashed lines indicate zero error.*</sub>

## Results & Validation

I ran the complete analysis script, reviewed both generated figures, and reopened the exported CSV files to verify the analysis workflow.

### Simulated Measurement Results

| Quantity | Reference | MAE | RMSE | Bias | Maximum Absolute Error (%) |
| :--- | ---: | ---: | ---: | ---: | ---: |
| Voltage (V) | 5 | 0.012 | 0.014142 | 0 | 0.4 |
| Current (A) | 0.1 | 0.0014 | 0.001732 | 0.001 | 3.0 |
| Power (W) | 0.5 | 0.006604 | 0.008791 | 0.005 | 3.412 |

<sub>*All results are derived from five simulated samples and predefined nominal reference values. They validate the analysis workflow on the example dataset only.*</sub>

## Key Takeaways

### Interpreting Measurement Errors

This was my first experience working with MAE, RMSE, and bias. I learned that these metrics describe different aspects of measurement deviations.

| Metric | Interpretation |
| :--- | :--- |
| MAE | Average magnitude of measurement errors |
| RMSE | Error magnitude with greater sensitivity to larger deviations |
| Bias | Mean signed error, indicating the average direction and magnitude of deviation |

In the simulated voltage dataset, the bias is zero while MAE and RMSE remain nonzero. This example helped me understand how positive and negative errors can cancel in the mean and why several error metrics are useful when evaluating measurement performance.

### Modular Analysis Functions

By separating electrical calculations and error analysis into individual functions, I developed a more reusable analysis structure.

These functions provide a foundation for processing different measurement datasets during future SmartBench experiments.

## Reflection & Next Steps

As my first experience with MATLAB, this milestone gave me a better understanding of its capabilities as an engineering tool. I was particularly impressed by how MATLAB combines programming, numerical computation, and data visualization within a single environment.

I learned how to process electrical data using vectors and matrices, visualize numerical results, and evaluate measurement errors using MAE, RMSE, and bias. These exercises also introduced me to how experimental data can be used to evaluate the performance of an electrical circuit.

I believe MATLAB will become a valuable tool throughout my electrical engineering studies, and I look forward to exploring more advanced numerical and engineering applications in the future.

For SmartBench, my next goal is to apply this workflow to real hardware measurements during P4.02 and further develop my understanding of experimental data analysis.

### Preparation for P4.02

- Process real SmartBench voltage and current measurements.
- Compare sensor readings with independent reference measurements.
- Handle zero current in resistance calculations and zero reference values in percentage error calculations.
- Validate input data and handle missing samples and timestamps.
- Preserve units in exported CSV column names.
- Replace `range()` with maximum-minus-minimum calculations and verify whether the workflow can run without additional toolboxes.
- Automate figure exports for repeated experiments.
- Calculate accumulated energy from power and timestamp data in Wh.
- Evaluate calibration and independent measurement validation using actual hardware data.

<sub>*These improvements are planned for future development. The P4.01 scripts and generated results remain unchanged.*</sub>

> [!NOTE]
> **Follow-up — December 29, 2026 (P2.04):** P2.04 produced the first real [30-second SmartBench CSV dataset](../P2.04_Firmware_Integration/data/P2.04_csv_data.csv) with 61 samples at 2 Hz. The dataset is available for P4.02; the P4.01 simulations and scripts remain unchanged.

## Related Documentation

- [SmartBench V1 — Main README](../../README.md)
- [Development Environment](../../docs/environment.md)
- [Project Specification & Roadmap](../../docs/project_plan.md)
- [Technical References](../../docs/references.md)
- [P2.04 — Firmware Integration & CSV Data Logging](../P2.04_Firmware_Integration/README.md)
