# Project Specification & Roadmap

*SmartBench V1 — Design Requirements and Experimental Plan*

**Last updated:** December 29, 2026

This document defines the planned system specifications,
development phases, hardware requirements, and
experimental validation strategy for SmartBench V1.

## Scope & Design Decisions

| Item | Design Baseline | Verification |
| :--- | :--- | :--- |
| Measurement | 1–5 V DC, ≤250 mA | Low-voltage prototype and current limit |
| MCU | `ESP32-C3-DevKitM-1 V1.0` | Board model and preliminary dimensions documented in P1.02; basic MCU operation and prototype I²C on GPIO4/GPIO5 verified in P2.01; exact module ordering suffix and final pin map pending |
| Sensor | `DFRobot SEN0291 INA219`, nominal 10 mΩ shunt | Module and R010 marking inspected in P1.02; I²C address 0x45 verified in P2.01; basic voltage, current, and power reporting verified in P2.02; live measurement and calculated load power integrated in P2.04; formal calibration and independent accuracy validation pending; do not reuse 0.1 Ω calibration settings |
| Display | `SSD1306` 128 × 64 I²C OLED, 3.3 V compatible | Physical pin labels and dimensions documented in P1.02; 3.3 V idle levels and I²C address 0x3C verified in P2.01; SSD1306-compatible display operation verified in P2.03 using U8g2; live INA219 display integration verified in P2.04; exact controller identity and pull-up topology remain pending |
| Power | USB for MCU; separate current-limited supply for load | Review shared ground and keep positive supply rails separate |
| PCB | Two-layer carrier board with plug-in modules | Verify footprints, antenna keepout, ERC/DRC, and Gerber files |
| Sampling | 2 Hz (500 ms) | P2.04: 61 samples over 30 s, 0.500 s intervals, no missing samples; long-term verification pending |
| Validation | Voltage error ≤2%; current error ≤5% at 50–230 mA; 30 min stability | Independent reference measurements using a DMM |

**CSV format:** `time_s,voltage_V,current_A,power_W`

<sub>*Design and validation targets remain unchanged. Preliminary physical inspection is documented in [P1.02 Component Inspection](../learning/P1.02_Component_Inspection/README.md) and its [mechanical dimensions](../learning/P1.02_Component_Inspection/mechanical_dimensions.md). Basic multimeter operation and bench power supply CV/CC behavior have been verified in [P1.03 Basic Electrical Testing](../learning/P1.03_Electrical_Testing/README.md). Basic MCU and I²C communication are verified in [P2.01](../learning/P2.01_ESP32_I2C/README.md). Basic INA219 measurements and a preliminary multimeter comparison are documented in [P2.02](../learning/P2.02_INA219/README.md). Independent OLED operation and the simulated-data dashboard are documented in [P2.03](../learning/P2.03_OLED/README.md). Live sensor-to-display integration and short-term CSV acquisition were verified in [P2.04](../learning/P2.04_Firmware_Integration/README.md). Formal calibration, independent accuracy validation, final interface assignments, and PCB fit remain pending.*</sub>

### Verified Prototype Communication Configuration

| Parameter | P2.01 Result |
| :--- | :--- |
| SDA / SCL | GPIO4 / GPIO5 |
| I²C clock | 100 kHz (configured) |
| Module supply and idle signal levels | Approximately 3.3 V |
| INA219 7-bit address | `0x45` |
| OLED 7-bit address | `0x3C` |
| Additional external pull-up resistors | None used in the successful prototype scan |

<sub>*Both devices repeatedly acknowledged their addresses on the shared bus. Final pin assignments and pull-up configuration will be verified during prototype acceptance (P2.05). See [P2.01](../learning/P2.01_ESP32_I2C/README.md) for measured resistance observations and test limitations.*</sub>

### INA219 Measurement Status

Basic load measurement and register-level diagnostic testing were performed in [P2.02](../learning/P2.02_INA219/README.md). Intermittent Calibration Register loss was observed; ESP32 reset restored normal reporting. During P2.04, a similar measurement failure reappeared after cycling the load supply. Alternating A/B tests (two trials per version) supported retaining a read-only Calibration Register operation as a temporary workaround. With the additional read enabled, the register remained at 4096 during the observed power cycle and measurements recovered. The underlying mechanism remains unresolved; the firmware does not implement automatic recalibration or fault-triggered reinitialization. The P6 calibration procedure, design targets, and independent validation plan remain unchanged.

### OLED Display Status

Independent OLED operation was verified in [P2.03](../learning/P2.03_OLED/README.md), including static text, dynamic display, and a voltage, current, and power dashboard using simulated data. The display update interval was 500 ms. Integrated live sensor-data display and short-term measurement sampling were verified in P2.04. Final prototype acceptance remains pending.

### Integrated Firmware & CSV Status

In [P2.04](../learning/P2.04_Firmware_Integration/README.md), the ESP32-C3, INA219, and OLED were integrated using the previously verified bus configuration. The firmware displays voltage, current, and calculated load power, and records SI-unit CSV data with timestamps relative to the first sample. The [30-second dynamic voltage dataset](../learning/P2.04_Firmware_Integration/data/P2.04_csv_data.csv) contains 61 samples with 0.500 s intervals and no missing samples. Reported voltage spans 2.225–5.021 V, current 19–49 mA, and calculated power 42.275–246.029 mW. These sensor readings do not revise the 5 V design limit or establish measurement accuracy. Final functional checks passed; P2.05 acceptance and interface freezing, P4.02 data analysis, and P6 formal validation remain pending.

### Deferred Features

- Cumulative energy display
- DC-DC converter efficiency analysis
- Wi-Fi connectivity
- Enclosure design
- SPICE simulation

> [!WARNING]
> **SmartBench V1 is limited to low-voltage DC circuits.**
>
> Mains and high-voltage work are outside the scope of this project.

## Development Roadmap

| Phase | Deliverables |
| :--- | :--- |
| `P0` | Development environment, ESP32/C++, KiCad practice, repository setup, and component selection |
| `P1` | Procurement, module inspection, tool safety, basic electrical testing, and soldering practice |
| `P2` | Breadboard module testing, integrated firmware, pin map, and CSV output |
| `P3` | Schematic, footprints, two-layer PCB, design review, Gerber files, and fabrication |
| `P4` | MATLAB practice and measurement data analysis |
| `P5` | PCB assembly, continuity checks, staged hardware bring-up, and regression testing |
| `P6` | Load testing, calibration, independent validation, stability testing, and experimental report |
| `P7` | Reproducible repository, final results, and project demonstration |

<sub>*For the latest public development status and completed milestones, see the [Main README](../README.md).*</sub>

## Planned Parts & Equipment

### Core Modules

- ESP32-C3 development board
- DFRobot SEN0291 INA219 power monitoring module
- SSD1306 128 × 64 I²C OLED display

### Passive Components & Prototyping

- 5 W load resistors: 22 Ω, 47 Ω, 100 Ω, and 220 Ω
- Breadboard, jumper wires, and prototyping board
- Headers, sockets, terminals, and protection components
- Custom two-layer PCB

### Laboratory Tools

- Digital multimeter with fused current input
- Temperature-controlled soldering iron
- Enclosed CV/CC DC power supply
- Calipers
- Protective equipment

<sub>*Detailed component quantities, exact models, suppliers, costs, and procurement status are maintained separately in the project BOM.*</sub>

## Experimental Test Plan

### Theoretical Load Conditions

| Load | Ideal Voltage | Ideal Current | Ideal Power | Test Purpose |
| ---: | ---: | ---: | ---: | :--- |
| 220 Ω | 5 V | 22.73 mA | 0.114 W | Low-current exploration |
| 100 Ω | 5 V | 50.00 mA | 0.250 W | Independent validation |
| 47 Ω | 5 V | 106.38 mA | 0.532 W | Calibration |
| 22 Ω | 5 V | 227.27 mA | 1.136 W | Independent validation |
| 100 Ω | 5 V | 50.00 mA | 0.250 W | 30-minute stability test |

<sub>*All values are theoretical calculations assuming a 5 V voltage across each nominal resistive load. The 220 Ω load is outside the specified current accuracy validation range of 50–230 mA.*</sub>

### Calibration & Independent Validation

The 47 Ω load is designated as the initial calibration
point. The 100 Ω and 22 Ω loads are reserved for
independent validation.

- Measure actual resistance and load-side voltage.
- Record independent reference voltage and current measurements.
- Keep calibration data separate from independent validation data.
- Document DMM accuracy and measurement limitations.
- Evaluate measurement errors using MATLAB.

### Stability Test

- **Load:** 100 Ω
- **Duration:** 30 minutes
- **Sampling rate:** 2 Hz
- **Expected samples:** Approximately 3,600

The stability test will evaluate measurement consistency,
timestamps, missing samples, and changes in voltage,
current, and power over time.

### Energy Calculation

Planned energy calculation in MATLAB:

```matlab
E_Wh = trapz(t, P) / 3600;
```
