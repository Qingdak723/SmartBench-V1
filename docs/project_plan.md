# Project Specification & Roadmap

*SmartBench V1 — Design Requirements and Experimental Plan*

**Last updated:** January 2, 2027

This document defines the planned system specifications,
development phases, hardware requirements, and
experimental validation strategy for SmartBench V1.

## Scope & Design Decisions

| Item | Design Baseline | Verification |
| :--- | :--- | :--- |
| Measurement | 1–5 V DC, ≤250 mA | Low-voltage prototype and current limit |
| MCU | `ESP32-C3-DevKitM-1 V1.0` | Board model and preliminary dimensions documented in P1.02; basic MCU operation and prototype I²C on GPIO4/GPIO5 verified in P2.01; GPIO4/GPIO5 electrical interfaces frozen in P2.05; header mating checked; exact module ordering suffix and assembled fit pending |
| Sensor | `DFRobot SEN0291 INA219`, nominal 10 mΩ shunt | Module and R010 marking inspected in P1.02; I²C address 0x45 verified in P2.01; basic voltage, current, and power reporting verified in P2.02; live measurement and calculated load power integrated in P2.04; formal calibration and independent accuracy validation pending; do not reuse 0.1 Ω calibration settings |
| Display | `SSD1306` 128 × 64 I²C OLED, 3.3 V compatible | Physical pin labels and dimensions documented in P1.02; 3.3 V idle levels and I²C address 0x3C verified in P2.01; SSD1306-compatible display operation verified in P2.03 using U8g2; live INA219 display integration verified in P2.04; exact controller identity and pull-up topology remain pending |
| Power | USB for MCU; separate current-limited supply for load | Shared ground and independent positive supply rails confirmed for the breadboard prototype in P2.05; P3.01 schematic retains the separate rails and common ground and includes a preliminary series input fuse; design review complete; actual fuse characteristics and protection effectiveness pending |
| PCB | Two-layer carrier board with plug-in modules | P3 design checks complete; fuseholder and terminal footprints revised from measurements; final manufacturing files reviewed and five-board order submitted January 2; production confirmation and assembled fit pending |
| Sampling | 2 Hz (500 ms) | P2.04: 61 samples over 30 s, 0.500 s intervals, no missing samples; long-term verification pending |
| Validation | Voltage error ≤2%; current error ≤5% at 50–230 mA; 30 min stability | Independent reference measurements using a DMM |

**CSV format:** `time_s,voltage_V,current_A,power_W`

<sub>*Design and validation targets remain unchanged. Preliminary physical inspection is documented in [P1.02 Component Inspection](../learning/P1.02_Component_Inspection/README.md) and its [mechanical dimensions](../learning/P1.02_Component_Inspection/mechanical_dimensions.md). Basic multimeter operation and bench power supply CV/CC behavior have been verified in [P1.03 Basic Electrical Testing](../learning/P1.03_Electrical_Testing/README.md). Basic MCU and I²C communication are verified in [P2.01](../learning/P2.01_ESP32_I2C/README.md). Basic INA219 measurements and a preliminary multimeter comparison are documented in [P2.02](../learning/P2.02_INA219/README.md). Independent OLED operation and the simulated-data dashboard are documented in [P2.03](../learning/P2.03_OLED/README.md). Live sensor-to-display integration and short-term CSV acquisition were verified in [P2.04](../learning/P2.04_Firmware_Integration/README.md). [P2.05 prototype acceptance](../learning/P2.05_Prototype_Acceptance/README.md) confirmed the 100 Ω and 47 Ω load tests and the electrical interface baseline. [P3](../learning/P3_PCB_Design/README.md) documents schematic and PCB design, footprint revisions, verification, and fabrication order submission. Formal calibration, independent accuracy validation, and assembled PCB fit remain pending.*</sub>

### Frozen Prototype Electrical Interfaces

| Parameter | Verified Prototype Configuration |
| :--- | :--- |
| SDA / SCL | GPIO4 / GPIO5 |
| I²C clock | 100 kHz (configured) |
| Module supply and idle signal levels | Approximately 3.3 V |
| INA219 7-bit address | `0x45` |
| OLED 7-bit address | `0x3C` |
| Additional external pull-up resistors | None used in the successful prototype scan |

<sub>*Both devices repeatedly acknowledged their addresses on the shared bus during P2.01. The [P2.05 pin map](../learning/P2.05_Prototype_Acceptance/pin_map.md) records the frozen signal and power interfaces, including independent load power and shared ground. In P3.01, optional 4.7 kΩ carrier pull-ups were reserved as DNP, retaining the initial prototype configuration. Exact onboard pull-up topology remains unverified. See [P2.01](../learning/P2.01_ESP32_I2C/README.md) for measured resistance observations and test limitations.*</sub>

### INA219 Measurement Status

Basic load measurement and register-level diagnostic testing were performed in [P2.02](../learning/P2.02_INA219/README.md). Intermittent Calibration Register loss was observed; ESP32 reset restored normal reporting. During P2.04, a similar measurement failure reappeared after cycling the load supply. Alternating A/B tests (two trials per version) supported retaining a read-only Calibration Register operation as a temporary workaround. With the additional read enabled, the register remained at 4096 during the observed power cycle and measurements recovered. The underlying mechanism remains unresolved; the firmware does not implement automatic recalibration or fault-triggered reinitialization. The P6 calibration procedure, design targets, and independent validation plan remain unchanged.

### OLED Display Status

Independent OLED operation was verified in [P2.03](../learning/P2.03_OLED/README.md), including static text, dynamic display, and a voltage, current, and power dashboard using simulated data. The display update interval was 500 ms. Integrated live sensor-data display and short-term measurement sampling were verified in P2.04. Functional acceptance with the integrated prototype was completed in P2.05.

### Integrated Firmware & CSV Status

In [P2.04](../learning/P2.04_Firmware_Integration/README.md), the ESP32-C3, INA219, and OLED were integrated using the previously verified bus configuration. The firmware displays voltage, current, and calculated load power, and records SI-unit CSV data with timestamps relative to the first sample. The [30-second dynamic voltage dataset](../learning/P2.04_Firmware_Integration/data/P2.04_csv_data.csv) contains 61 samples with 0.500 s intervals and no missing samples. Reported voltage spans 2.225–5.021 V, current 19–49 mA, and calculated power 42.275–246.029 mW. These sensor readings do not revise the 5 V design limit or establish measurement accuracy. Final functional checks passed. P2.05 acceptance and interface freezing are complete; P4.02 data analysis and P6 formal validation remain pending.

### Prototype Acceptance (P2.05)

The two resistive load tests confirmed functional operation of the integrated prototype. Preliminary DMM comparisons showed matching displayed voltages and differences in current readings. An increase in indicated current was observed after removing the series-connected DMM during the 47 Ω test; the cause remains unverified. See [P2.05](../learning/P2.05_Prototype_Acceptance/README.md) for the observed readings and [Pin Map](../learning/P2.05_Prototype_Acceptance/pin_map.md) for the P3 electrical baseline. The existing design targets and P6 validation plan remain unchanged.

### Carrier PCB Schematic Baseline (P3.01)

The formal carrier schematic was completed and checked on December 29, 2026. The logical netlist preserves the P2.05 GPIO4/GPIO5 I2C interfaces, 3.3 V module supply, common ground, and independent current-limited load supply.

| Design item | P3.01 baseline |
| :--- | :--- |
| Module interfaces | ESP32-C3 development board and two four-pin module connectors; physical fit pending |
| Load connections | J3 DC input, J4 load output, J5 wire interface to INA219 measurement terminals; screw terminals, proposed 5.08 mm pitch |
| Input protection | F1 in series between DC_IN+ and INA_IN+; 500 mA preliminary rating, final part and protection review pending |
| I2C adjustment | Two 4.7 kΩ pull-up positions, DNP by default |
| Supply decoupling | Two 100 nF capacitors on 3V3–GND, intended near INA219 and OLED respectively |
| Test access | Seven test points for the seven functional nets |
| Verification | Final ERC: 0 errors, 0 warnings; seven functional nets cross-checked; four existing ignored ERC checks remain |

See the [P3.01 development log](../learning/P3_PCB_Design/README.md), [carrier PCB pin map](../learning/P3_PCB_Design/pin_map.md), and [ERC report](../learning/P3_PCB_Design/validation/erc_report.txt) for connector assignments, validation scope, and remaining checks.

The existing 1–5 V DC, ≤250 mA design envelope remains unchanged. F1 is an additional protection measure; the external DC supply must be current-limited. Exact terminal and fuse parts, footprint fit, module pull-up and onboard decoupling topology, PCB performance, and protection effectiveness remain pending.

### Carrier PCB Layout (P3.03 — December 30 baseline)

The digital layout was completed on December 30, 2026. The board preserves the P3.01 electrical baseline, with the following implemented layout parameters recorded from the saved KiCad project.

| Layout item | Implemented design |
| :--- | :--- |
| Board outline | 95 × 85 mm; 1.6 mm nominal thickness |
| Copper layers | F.Cu and B.Cu |
| Mounting | Four 3.2 mm M3 mounting holes |
| Routing defaults | Default: 0.25 mm; Power: 0.50 mm; Load: 0.80 mm; all three net classes use 0.20 mm clearance |
| Load path | Main positive traces: 0.80 mm; direct common GND return: 0.50 mm; load test-point branches: 0.25 mm |
| Vias | 0.80 mm outer diameter; 0.40 mm drill |
| Ground plane | B.Cu; 0.30 mm clearance, 0.25 mm minimum copper width, 0.30 mm thermal gap, 0.50 mm thermal spoke width |
| Module envelopes | Preliminary drawing-layer reserves: OLED 30 × 30 mm; INA219 26 × 34 mm |
| Footprint selections | Custom 5 × 20 mm horizontal fuseholder footprint with 22.6 mm pad pitch; 5.08 mm terminal and 2.54 mm module header footprints; all subject to physical fit |
| Decoupling placement | C1 near J2 (OLED); C2 near J1 (INA219); the P3.01 intended reference locations were reversed during layout. Both remain 100 nF between 3V3 and GND. |
| DRC | 0 errors, 0 warnings, 0 unconnected items, 0 schematic parity issues; tuning profile track geometries remains ignored |

The [P3.03 development record](../learning/P3_PCB_Design/README.md) / [DRC report](../learning/P3_PCB_Design/validation/drc_report.txt) document the routed board and validation scope. The ESP32 antenna region is drawn beyond the board outline; actual RF performance and assembled clearances remain to be verified.

### Final Carrier PCB Configuration (January 2, 2027)

The footprint and manufacturing review is complete for the current pre-assembly scope. The December 30 layout table above is retained as a historical baseline.

| Item | Final configuration / status |
| :--- | :--- |
| F1 footprint | 22.80 mm pad pitch; 1.80 mm drill; 3.00 mm pad diameter |
| J3 / J4 / J5 | 5.08 mm pitch retained; 1.50 mm drill; 2.60 mm pad size |
| U1 / J1 / J2 headers | 0.90 mm / 1.00 mm drills; header mating checked |
| C1 / C2 | 100 nF, selected 50 V radial ceramic; 2.50 mm board pitch, 0.80 mm drill; purchase and actual fit pending |
| PCB fabrication | 95 × 85 mm, FR-4, 2 layers, 1.6 mm, 1 oz outer copper; green mask, white silkscreen, lead-free OSP |
| Final validation | January 2 ERC and enabled DRC: 0 errors and warnings; GUI unconnected and schematic parity counts 0 |
| Order status | Five boards ordered from JLCPCB on January 2; production artwork confirmation and delivery pending |

See the [P3 development record](../learning/P3_PCB_Design/README.md), [final ERC](../learning/P3_PCB_Design/validation/final_erc.rpt), [final DRC](../learning/P3_PCB_Design/validation/final_drc.rpt), and [submitted Gerber package](../manufacturing/SmartBench_V1_REV1.0_Gerber.zip). Operating limits, calibration targets, and the measurement validation plan remain unchanged. Actual component fit, assembly clearance, fuse characteristics, and electrical performance remain pending.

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
| `P1` | Procurement, module inspection, tool safety, and basic electrical testing |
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
