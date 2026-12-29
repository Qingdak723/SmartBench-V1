# SmartBench V1

*DC Power Monitoring & Analysis System*

![Status](https://img.shields.io/badge/Status-In_Development-2F81F7?style=flat-square)
![MCU](https://img.shields.io/badge/MCU-ESP32--C3-475569?style=flat-square)
![Sensor](https://img.shields.io/badge/Sensor-INA219-475569?style=flat-square)
![Hardware](https://img.shields.io/badge/Hardware-KiCad-E84A27?style=flat-square)

SmartBench is a personal hardware project I started during my first winter break as an Electrical Engineering student at the University of Illinois Urbana-Champaign. The goal is to develop a low-voltage DC power monitoring system that measures voltage, current, and power, displays real-time readings, and records measurement data for further analysis.

I am developing the system through component selection, circuit design, embedded programming, PCB design, hardware assembly, and experimental validation.

## Project Status & Roadmap

> [!NOTE]
> **In development — P2: Module Testing & Firmware Integration**
>
> All P0 preparation milestones and the P4.01 MATLAB exercises have been completed. Hardware procurement (P1.01), component inspection (P1.02), and electrical testing (P1.03) are complete. Soldering practice (P1.04) remains pending. P2.01 (ESP32 & I²C Communication), P2.02 (INA219 Current & Power Monitoring), P2.03 (OLED Display), and P2.04 (Firmware Integration & CSV Data Logging) are complete. P2.05 prototype acceptance and interface freezing remain pending.
>
> The ESP32-C3, INA219, and OLED now operate together on a shared I²C bus. Live voltage, current, and calculated power display and serial CSV output were verified at 2 Hz over a 30-second dynamic voltage test (61 samples, no missing samples). Alternating A/B tests supported retaining an additional calibration-register read as a temporary firmware workaround for the load-power-cycle measurement issue; its root cause remains unresolved. Final cold start, load supply power cycle, and ESP32 reset checks passed. Formal measurement accuracy, long-term stability, final pin map, and PCB performance remain unverified.

<sub>*Last updated: December 29, 2026*</sub>

### Preparation

- [x] `P0.01` — Development environment setup
- [x] `P0.02` — ESP32/C++ firmware experiments
- [x] `P0.03` — KiCad PCB design practice
- [x] `P0.04` — Repository setup and component pre-order preparation
- [ ] `P1` — Procurement, hardware inspection, electrical testing, and soldering practice *(3/4 tasks complete)*

### Hardware & Firmware Development

- [ ] `P2` — Module testing and firmware integration *(4/5 tasks complete)*
- [ ] `P3` — SmartBench PCB design and fabrication

### Analysis & Validation

- [x] `P4.01` — MATLAB analysis using simulated data
- [ ] `P4.02` — Real measurement data analysis
- [ ] `P5` — PCB assembly and hardware bring-up
- [ ] `P6` — Calibration and experimental validation
- [ ] `P7` — Final documentation and project demonstration

## Design Goals

- **Operating range** — Monitor low-voltage DC circuits operating at 1–5 V and up to 250 mA.
- **Electrical measurement** — Measure voltage, current, and power using an INA219 sensor.
- **Real-time display** — Display measurement readings on an OLED screen.
- **Data acquisition** — Record measurement data in CSV format over serial communication at 2 Hz.
- **Hardware integration** — Design and assemble a custom two-layer carrier PCB.
- **Data analysis** — Evaluate measurement accuracy, energy consumption, and system stability using MATLAB.

<sub>*All specifications in this section represent planned design targets.*</sub>

## System Architecture

### Core Hardware Components

| Component | Planned Selection | Function |
| :--- | :--- | :--- |
| Microcontroller | `ESP32-C3-DevKitM-1` | Data acquisition and processing |
| Power sensor | `DFRobot SEN0291 INA219` · 10 mΩ nominal shunt | Voltage and current measurement |
| Display | `SSD1306` · 128 × 64 I²C OLED | Real-time measurement display |
| PCB | Custom two-layer carrier board | Hardware integration |

<sub>*The initial I²C communication configuration and detected device addresses are documented in [P2.01](learning/P2.01_ESP32_I2C/README.md). Final pin assignments, pull-up configurations, and calibration settings remain subject to prototype validation.*</sub>

### Planned Architecture

```text
USB ──> ESP32-C3 ── I²C ── INA219
             ├───── I²C ── OLED
             └──── Serial CSV ──> MATLAB

Current-limited DC Supply ──> INA219 ──> Load
```

<sub>*Functional architecture of the planned system. Detailed power connections and grounding are omitted from this diagram.*</sub>

> [!WARNING]
> **SmartBench V1 is designed for low-voltage DC circuits only.**
>
> The MCU and load supply positive rails must not be interconnected. Verify grounding, wiring, and current limits before powering the system.

## Quick Start

The following tools are used throughout SmartBench development:

- **Arduino IDE** — ESP32 firmware development
- **KiCad** — Schematic and PCB design
- **MATLAB** — Measurement data analysis

The [integrated prototype firmware and operating instructions](learning/P2.04_Firmware_Integration/README.md) are available for Arduino IDE. The P4.01 MATLAB exercises use simulated measurements; the [real P2.04 measurement dataset](learning/P2.04_Firmware_Integration/data/P2.04_csv_data.csv) is available for subsequent P4.02 analysis.

See the [Development Environment](docs/environment.md) for software versions, dependencies, and configuration details.

<sub>*Prototype wiring and operation are documented in P2.04. Final interface assignments and PCB assembly instructions remain subject to P2.05 and later validation.*</sub>

## Project Motivation

With previous experience in AI research and software development, I wanted to gain more hands-on hardware experience and prepare myself for future research and internship opportunities. I started SmartBench to apply what I learned from my first-semester courses and explore embedded systems, PCB design, hardware prototyping, and experimental data analysis.

I also hope to make SmartBench a reusable tool for my future electronics projects and gradually expand its capabilities as I gain more experience in electrical engineering.

## Development Log

### [`P0.01` — Development Environment](docs/environment.md)

I set up the development tools and dependencies required for SmartBench and verified the initial software environment.

### [`P0.02` — ESP32 & C++ Fundamentals](learning/P0.02_ESP32_CPP/README.md)

I progressed from basic serial and GPIO programming exercises to a simulated power monitor with independently scheduled tasks using `millis()`.

### [`P0.03` — KiCad & PCB Design](learning/P0.03_KiCad_Practice/README.md)

I practiced the PCB design workflow by creating a two-layer LED circuit, including schematic design, component placement, routing, and design rule checks.

### `P0.04` — Repository Setup & Component Selection

I organized the SmartBench repository, researched and selected the core hardware components, and prepared a bill of materials for the upcoming procurement stage.

### [`P4.01` — MATLAB Analysis](learning/P4.01_MATLAB_Practice/README.md)

I developed a MATLAB workflow for processing simulated electrical measurements, calculating electrical quantities, visualizing data, and analyzing measurement errors.

### `P1.01` — Hardware Procurement

I received the core hardware, prototyping materials, and tools selected for SmartBench.

### [`P1.02` — Component Inspection](learning/P1.02_Component_Inspection/README.md)

I inspected the physical modules, verified available hardware specifications, and recorded mechanical dimensions to prepare for future carrier PCB design.

### [`P1.03` — Basic Electrical Testing & Power Supply Verification](learning/P1.03_Electrical_Testing/README.md)

I inspected my electrical testing equipment, measured the load resistors, and verified the DC power supply's CV/CC behavior and current-limiting function.

### [`P2.01` — ESP32 & I²C Communication](learning/P2.01_ESP32_I2C/README.md)

I verified basic ESP32-C3 operation on physical hardware, studied I²C communication, and successfully detected the INA219 and OLED individually and together on a shared I²C bus. This was my first integration of SmartBench's three core modules.

### [`P2.02` — INA219 Current & Power Monitoring](learning/P2.02_INA219/README.md)

I studied the INA219 measurement principles, adapted the DFRobot Arduino example, and verified basic voltage, current, and power readings with a resistive load. I also investigated intermittent connections and calibration register loss, verified reset-based recovery, and performed a preliminary multimeter comparison.

### [`P2.03` — OLED Display](learning/P2.03_OLED/README.md)

I verified the SSD1306 OLED module, learned how to update numerical data and graphics dynamically, and developed a SmartBench dashboard prototype using simulated voltage, current, and power readings.

### [`P2.04` — Firmware Integration & CSV Data Logging](learning/P2.04_Firmware_Integration/README.md)

I independently combined the INA219 and OLED firmware, developed a real-time dashboard and timestamped CSV logging, and used A/B testing to investigate a recurring measurement fault. I verified 2 Hz acquisition with 61 real samples over a 30-second dynamic voltage experiment and completed the final functional checks.

## Testing & Validation

### Validation Targets

| Parameter | Target |
| :--- | :--- |
| Voltage measurement error | $`\color{#2F81F7}{\le 2\%}`$ |
| Current measurement error | $`\color{#2F81F7}{\le 5\%}`$ within 50–230 mA |
| Stability test | $`\color{#2F81F7}{30\text{ min}}`$ of continuous monitoring |
| Data recording rate | $`\color{#2F81F7}{2\text{ Hz}}`$ |
| Reference measurement | Independent digital multimeter |

<sub>*These specifications are validation targets. Initial INA219 measurement results and a preliminary current comparison are documented in [P2.02](learning/P2.02_INA219/README.md). Short-term 2 Hz acquisition and live display verification are documented in [P2.04](learning/P2.04_Firmware_Integration/README.md). Formal calibration and independent accuracy and stability validation remain pending.*</sub>

### Planned Investigation

I plan to investigate the following aspects of measurement performance during hardware testing:

- Low-current measurement accuracy
- Sensor offset and measurement resolution
- Calibration and independent verification
- Potential sources of measurement error
- Long-term measurement stability

## Known Limitations & Future Development

SmartBench V1 is currently designed for small, low-voltage DC circuits. Its planned measurement range limits its application to higher-power loads, while its sampling rate limits the analysis of rapidly changing electrical signals.

### Potential Improvements

- **Measurement range** — Support a wider range of operating voltages and currents.
- **Measurement quality** — Improve accuracy, calibration, and sampling capabilities.
- **Automation** — Introduce automated data logging and measurement alerts.
- **Multi-channel monitoring** — Enable simultaneous measurement of multiple points.
- **Power electronics analysis** — Explore DC-DC converter efficiency measurement.

I hope to continue developing SmartBench alongside my electrical engineering studies and apply what I learn to future versions of the system.

## Project Resources

- [Project Specification and Roadmap](docs/project_plan.md)
- [Technical References](docs/references.md)