# P1.03 — Basic Electrical Testing & Power Supply Verification

*Inspecting measurement tools and verifying low-voltage DC power supply behavior.*

![Status](https://img.shields.io/badge/Status-Completed-2F81F7?style=flat-square)
![Hardware](https://img.shields.io/badge/Hardware-DC--152D-475569?style=flat-square)
![Testing](https://img.shields.io/badge/Testing-CV%20%2F%20CC-E84A27?style=flat-square)

In this stage, I inspected my electrical testing equipment, measured the resistance of my load resistors, and verified the CV/CC operating behavior of my DC bench power supply.

> [!NOTE]
> **Validation scope:** Basic multimeter operation, resistor measurements, unloaded and loaded voltage measurements, CV/CC transitions, and current-limiting behavior were tested. Independent current calibration remains pending.

## Development Objective

I had already used multimeters and DC power supplies in my Introduction to Electronics course, so these tools were more familiar to me than most of the other equipment I purchased for SmartBench. However, my previous experience was mainly within guided course labs.

For this stage, I wanted to become more comfortable using these instruments independently, verify my load resistors, and understand how my bench power supply behaves under different load conditions.

## Development Environment

| Equipment | Model / Specification |
|---|---|
| Digital Multimeter | UNI-T UT39C+ |
| DC Power Supply | DINGCE DC-152D |
| Power Supply Output | 0–15 V, 0–2 A |
| Load Resistors | 22 Ω, 47 Ω, 100 Ω, 220 Ω (5 W) |
| Additional Resistor | 330 Ω (¼ W, ±1%) |

*Full software and hardware environment details are maintained in [docs/environment.md](../../docs/environment.md).*

## Development Process

### 1. Digital Multimeter Inspection

I inspected the multimeter, test leads, measurement terminals, and continuity function.

| Test | Result |
|---|---|
| Open-circuit display | OL |
| Continuity test | Audible beep |
| Test lead resistance | 0.1 Ω |

### 2. Load Resistor Measurements

I measured five resistors using the 400 Ω range and recorded their readings.

| Nominal Resistance | Raw Reading | Corrected Resistance |
|---:|---:|---:|
| 22 Ω | 22.3 Ω | 22.2 Ω |
| 47 Ω | 46.7 Ω | 46.6 Ω |
| 100 Ω | 98.3 Ω | 98.2 Ω |
| 220 Ω | 216.1 Ω | 216.0 Ω |
| 330 Ω | 326.0 Ω | 325.9 Ω |

*Corrected values account for the measured 0.1 Ω test lead resistance.*

I also measured two additional 330 Ω resistors to compare sample consistency.

| Sample | Raw Reading | Corrected Resistance |
|---|---:|---:|
| 1 | 326.0 Ω | 325.9 Ω |
| 2 | 328.2 Ω | 328.1 Ω |
| 3 | 327.5 Ω | 327.4 Ω |

The three samples had an average corrected resistance of approximately 327.13 Ω.

The first sample fell slightly below the nominal ±1% tolerance range. Considering the multimeter's specified accuracy, I could not conclusively determine whether it was outside the resistor's actual tolerance.

### 3. DC Power Supply Verification

I inspected the DINGCE DC-152D and tested its output under unloaded and loaded conditions.

**Unloaded Output**

| Parameter | Result |
|---|---:|
| Supply Voltage | 5.00 V |
| Supply Current | 0.000 A |
| Multimeter Voltage | 5.01 V |
| Operating Mode | CV |

**CV / CC Transition Tests**

| Load | Supply Voltage | Supply Current | Mode |
|---|---:|---:|---|
| 100 Ω | 5.00 V | 0.053 A | CV |
| 100 Ω | 2.31 V | 0.026 A | CC |
| 22 Ω | 1.16 V | 0.056 A | CC |
| 22 Ω | 2.22 V | 0.103 A | CC |

I observed the power supply automatically transition between CV and CC modes as the load and current limit changed.

**Independent Voltage Measurements**

| Test Condition | Supply Display | Multimeter |
|---|---:|---:|
| Unloaded | 5.00 V | 5.01 V |
| 100 Ω Load (CV) | 5.00 V | 5.01 V |
| 100 Ω Load (CC) | 2.31 V | 2.32 V |

**Current-Limiting Verification**

Using the 22 Ω load resistor, I adjusted the current limit to approximately 100 mA.

- Power supply voltage: 2.22 V
- Power supply current: 0.103 A
- Calculated current using the corrected resistance: approximately 100 mA
- Operating mode: CC

The power supply maintained stable displayed readings during an extended observation period. The exact duration was not recorded.

> [!WARNING]
> The DC-152D current display has not been independently calibrated. Current readings and calculated values are preliminary and should not be treated as verified accuracy measurements.

## Results & Validation

- Verified basic multimeter continuity and resistance measurement functions.
- Measured five load resistors and recorded their corrected resistance values.
- Verified the DC power supply's 5 V unloaded output.
- Successfully observed CV-to-CC and CC-to-CV transitions.
- Demonstrated current-limiting behavior at approximately 100 mA.
- Observed stable operation under the 22 Ω load.
- Completed the final equipment and workspace inspection.

## Reflection & Next Steps

This stage gave me more opportunities to use familiar instruments independently. I practiced resistance and voltage measurements, observed CV/CC transitions, and verified the power supply's current-limiting behavior.

I also learned to pay more attention to measurement accuracy when comparing instrument readings with calculated values. These checks will be useful when I begin integrating and testing the SmartBench modules.

Next, I will begin testing the individual hardware modules and prepare the electrical connections for assembly.

## Related Documentation

- [Main README](../../README.md)
- [Development Environment](../../docs/environment.md)
- [Project Plan](../../docs/project_plan.md)
- [Technical References](../../docs/references.md)
- [P1.02 — Component Inspection & Measurement](../P1.02_Component_Inspection/README.md)
