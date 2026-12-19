# Project specification and roadmap

## Scope and design decisions (planned)

| Item | Baseline | Verification |
|---|---|---|
| Measurement | 1–5 V DC, ≤250 mA | Low-voltage prototype and current limit |
| MCU | ESP32-C3-DevKitM-1-N4X | Confirm physical board, pinout and dimensions |
| Sensor | DFRobot SEN0291 INA219, nominal 10 mΩ | Confirm module/shunt; do not reuse 0.1 Ω calibration |
| Display | SSD1306 128×64 I²C, 3.3 V compatible | Confirm controller, pinout, address and pull-ups |
| Power | USB for MCU; separate current-limited supply for load | Review shared ground and keep positive supply rails separate |
| PCB | Two-layer carrier, plug-in modules | Verify footprint, antenna keepout, ERC/DRC and Gerbers |
| Sampling | 2 Hz (500 ms); CSV: time_s,voltage_V,current_A,power_W | Verify timestamps, units and missed samples |
| Validation | V ≤2%; I ≤5% at 50–230 mA; 30 min stability | Targets only; independent DMM comparison |

Optional features deferred: display of cumulative energy, buck-converter efficiency, Wi-Fi, enclosure and SPICE. No mains/high-voltage work.

## Roadmap

| Phase | Deliverables | Status (2026-12-19) |
|---|---|---|
| P0 | Environment, ESP32/C++, KiCad practice and repository | 2/4 tasks complete |
| P1 | Procurement, module inspection, tool safety | Not started |
| P2 | Breadboard module tests, integrated firmware, pin map, CSV | Not started |
| P3 | Schematic, footprints, two-layer PCB, design review, Gerber | Not started |
| P4 | MATLAB Onramp and CSV analysis | Not started |
| P5 | Assembly, continuity checks, staged bring-up, regression | Not started |
| P6 | Load tests, calibration, independent validation, stability and report | Not started |
| P7 | Reproducible repository, results and project presentation | Not started |

## Planned parts

ESP32-C3 DevKitM-1 (2); SEN0291 (1); 128×64 SSD1306 I²C OLED (2); 22/47/100/220 Ω 5 W resistors (2 each); breadboard, jumpers, prototyping board; headers, sockets, terminals and protection components; two-layer PCB. Tools include a DMM with fused current input, temperature-controlled soldering iron, enclosed CV/CC supply, calipers and protective equipment. Actual purchases and dimensions are not confirmed.

## Test plan (theoretical values only)

| Load | Ideal voltage | Ideal current | Ideal power | Purpose |
|---|---:|---:|---:|---|
| 220 Ω | 5 V | 22.73 mA | 0.114 W | Low-current exploration (outside accuracy target) |
| 100 Ω | 5 V | 50 mA | 0.250 W | Independent validation |
| 47 Ω | 5 V | 106.38 mA | 0.532 W | Calibration |
| 22 Ω | 5 V | 227.27 mA | 1.136 W | Independent validation |
| 100 Ω | 5 V | 50 mA | 0.250 W | Supervised 30-minute stability; approximately 3600 samples at 2 Hz |

Actual resistance, reference voltage/current, timestamps, error, power and energy remain unmeasured. Use measured resistance and load-side voltage, distinguish calibration data from independent verification, and document DMM limitations. MATLAB planned energy calculation: `trapz(t,P)/3600` Wh with time in seconds.

