# P2.05 — Prototype Acceptance & Interface Freeze

*Final breadboard prototype verification and preparation for PCB design.*

![Status](https://img.shields.io/badge/Status-Completed-2F81F7?style=flat-square)
![Hardware](https://img.shields.io/badge/Hardware-Prototype-475569?style=flat-square)
![Focus](https://img.shields.io/badge/Focus-Verification-475569?style=flat-square)

**Development date:** December 29, 2026

I completed the final verification of the SmartBench breadboard prototype using two resistive loads and confirmed the electrical interfaces required for the upcoming PCB design.

## Prototype Verification

I tested the integrated firmware developed in [P2.04 — Firmware Integration](../P2.04_Firmware_Integration/README.md) using 100 Ω and 47 Ω loads, with a digital multimeter (DMM) as the measurement reference.

| Load | Parameter | DMM | SmartBench |
| :--- | :--- | ---: | ---: |
| 100 Ω | Voltage | 4.99 V | 4.99 V |
| 100 Ω | Current | 49.6–49.7 mA | 47–49 mA |
| 47 Ω | Voltage | 4.97 V | 4.97 V |
| 47 Ω | Current | 101.2–102.3 mA | ≈100 mA |

During the 47 Ω load test, I observed that the SmartBench current reading increased to 103–105 mA after removing the series-connected multimeter. The multimeter's burden voltage may have contributed to this difference; the cause has not been independently verified.

> [!NOTE]
> Both load tests confirmed functional operation of the integrated prototype. The readings are preliminary observations, and formal calibration, measurement accuracy verification, and long-duration stability testing remain scheduled for P6.

## Interface Freeze

| Parameter | Final Configuration |
| :--- | :--- |
| SDA | GPIO4 |
| SCL | GPIO5 |
| I²C clock | 100 kHz (configured) |
| INA219 address | `0x45` |
| OLED address | `0x3C` |
| Module supply | 3.3 V |
| Sampling rate | 2 Hz |
| Power configuration | Independent load supply, common GND |

The electrical interfaces will serve as the design baseline for P3. Detailed connections and the wiring diagram are available in the [Pin Map](pin_map.md). Mechanical dimensions are documented in [P1.02 — Mechanical Dimensions](../P1.02_Component_Inspection/mechanical_dimensions.md), with final footprint verification scheduled for P3.02.

## Final Prototype

![Completed SmartBench breadboard prototype](figures/final_prototype.jpeg)

<sub>*Completed SmartBench breadboard prototype operating with a 47 Ω resistive load.*</sub>

With the breadboard prototype verified and its electrical interfaces confirmed, I have completed P2 and am ready to begin the carrier PCB design.

> [!NOTE]
> **Follow-up — December 29, 2026 (P3.01):** The [formal carrier schematic](../P3.01_Formal_Schematic/README.md) has been completed using the frozen prototype interfaces. The final schematic passed ERC with 0 errors and 0 warnings, and its seven functional nets were cross-checked. Footprint fit and physical validation remain pending.
