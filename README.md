# SmartBench V1

**DC Power Monitoring & Analysis System**

An undergraduate electrical engineering project exploring low-voltage DC power measurement, embedded firmware, PCB design, and experimental data analysis.

## Project status

**In development — software preparation (P0).** As of 2026-12-19, the development environment is ready and ESP32/C++ learning exercises have been completed at the compilation level. Hardware has not yet been connected, and no measurement accuracy or PCB performance has been verified.

## Design goals

- Monitor a 1–5 V DC load at up to 250 mA.
- Measure voltage, current and power using an INA219-based sensor.
- Display V/I/P on an SSD1306 OLED and log CSV over serial at 2 Hz.
- Design and assemble a two-layer modular carrier PCB.
- Analyze real measurements, energy and stability in MATLAB.

Planned hardware: ESP32-C3-DevKitM-1, DFRobot SEN0291 INA219 (nominal 10 mΩ shunt), and SSD1306 128×64 I²C OLED. Exact pin assignments, addresses, dimensions, pull-ups and calibration will be verified with physical modules.

## Planned architecture

```text
USB ──> ESP32-C3 ── I²C ── INA219
             └───── I²C ── OLED
             └──── Serial CSV ──> MATLAB

Separate current-limited DC supply ── INA219 ── Load
```

The MCU and load supply positive rails must not be interconnected. Grounding and wiring require review before energizing. This is a low-voltage DC project only.

## Documentation

- [Design specification and roadmap](docs/project_plan.md)
- [Environment and dependency versions](docs/environment.md)
- [Technical references](docs/references.md)
- [Compilation evidence](learning/P0.02_ESP32_CPP/compilation_log.md)
- [Learning and debugging notes](learning/P0.02_ESP32_CPP/design_debug_notes.md)

## Planned validation

Voltage error ≤2%, current error ≤5% within 50–230 mA, and a supervised 30-minute stability test. These are targets, not measured results.

The final repository will include firmware, KiCad design files, manufacturing outputs, raw measurement data and MATLAB scripts as they become available.

