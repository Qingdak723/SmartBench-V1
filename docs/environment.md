# Development Environment

*SmartBench V1 — P0.01 Environment Setup*

**Initial environment recorded:** December 18, 2026  
**Last updated:** January 2, 2027

I set up the following development environment before starting the firmware, PCB design, and data analysis stages of SmartBench.

This document records the initial P0.01 configuration and subsequent environment updates.

## Software & Development Tools

| Tool | Version |
| :--- | :--- |
| Operating System | Windows 11 |
| KiCad | 10.0 |
| Arduino IDE | 2.3.11 |
| ESP32 Board Package | 4.0.0 |
| MATLAB | R2026b Update 3 (Academic) |
| Git | 2.56.1.windows.2 |
| VS Code | 1.151.1 x64 |
| GitHub Desktop | 4.0.1 x64 |

### Configuration

- **Arduino target:** `ESP32C3 Dev Module`
- **Git default branch:** `main`
- **Git editor:** `code --wait`

## Arduino Dependencies

| Library | Version |
| :--- | :--- |
| DFRobot_INA219 | 1.0.0 |
| Adafruit SSD1306 | 2.5.18 (initial environment; not used in P2.03) |
| U8g2 | 2.36.19 (installed and verified in P2.03) |
| Adafruit GFX Library | 2.0.1 |
| Adafruit BusIO | 1.17.4 |
| Wire | Provided by the ESP32 core |
| Adafruit NeoPixel | 1.16.0 (added in P2.01 for RGB LED diagnostics) |

<sub>*Wire communication was verified in P2.01, and basic physical INA219 measurement functionality was verified in P2.02. Independent OLED display functionality was verified in P2.03 using U8g2 and simulated data. P2.04 verified integrated operation using Wire, DFRobot_INA219, and U8g2. Adafruit NeoPixel was installed for troubleshooting; the onboard RGB LED issue remains unresolved.*</sub>

## Hardware Communication Verification (P2.01)

**Recorded:** December 26, 2026

| Item | Verified Configuration / Observation |
| :--- | :--- |
| Arduino IDE | 2.3.11 |
| Arduino target | `ESP32C3 Dev Module` |
| USB-to-UART bridge | CP2102N |
| Windows driver | Silicon Labs CP210x VCP (installed version not recorded) |
| Serial port | COM3 (test computer) |
| Serial baud rate | 115200 |

The CP210x driver resolved Windows Device Manager Error Code 28 and enabled firmware upload and serial communication. The physical MCU, GPIO output, and Wire library were exercised successfully. The onboard RGB LED remains unresolved following diagnostics with the built-in RGB function and Adafruit NeoPixel.

See [P2.01 — ESP32 & I²C Communication](../learning/P2.01_ESP32_I2C/README.md) for the actual shared-bus configuration and test results.

## INA219 Measurement Verification (P2.02)

**Recorded:** December 28, 2026

| Item | Verified Configuration / Observation |
| :--- | :--- |
| Sensor | DFRobot SEN0291 INA219 |
| Driver library | DFRobot_INA219 v1.0.0 |
| I²C configuration | GPIO4 / GPIO5, 100 kHz (configured), address 0x45 |
| Serial baud rate | 115200 |
| Default Calibration Register | 4096 (0x1000) |
| Test loop delay | 1000 ms |
| Manual linear calibration | Disabled |

I adapted the official DFRobot Arduino example and verified basic voltage, current, and power reporting with a resistive load. Direct I²C register access was used to investigate intermittent calibration loss, and ESP32 reset was verified as a recovery method. The cause of the register loss remains unresolved. The test did not modify the third-party driver library or establish final measurement accuracy.

See [P2.02 — INA219 Current & Power Monitoring](../learning/P2.02_INA219/README.md) for the experimental results and diagnostic code.

## OLED Display Verification (P2.03)

**Recorded:** December 29, 2026

| Item | Verified Configuration / Observation |
| :--- | :--- |
| Display | SSD1306 128 × 64 OLED |
| Library | U8g2 v2.36.19 |
| I²C address | 0x3C |
| SDA / SCL | GPIO4 / GPIO5 |
| Buffer mode | Full Buffer |
| Display update interval | 500 ms (2 Hz) |

I verified static text, dynamic numerical display, and a dashboard prototype using simulated electrical data. The U8g2 configuration explicitly specifies the I²C pins used in P2.01. Live INA219 display integration was subsequently verified in P2.04.

See [P2.03 — OLED Display](../learning/P2.03_OLED/README.md) for the tested sketches and hardware photographs.

## Integrated Firmware Verification (P2.04)

**Recorded:** December 29, 2026

| Item | Verified Configuration / Observation |
| :--- | :--- |
| Arduino target | `ESP32C3 Dev Module` |
| Libraries | Wire, DFRobot_INA219, U8g2 (existing dependencies) |
| Shared I2C configuration | GPIO4 / GPIO5, 100 kHz (configured), INA219 0x45, OLED 0x3C |
| Serial baud rate | 115200 |
| Sampling & display update interval | 500 ms |
| CSV timing | Relative to first sample; 61 samples over 30 s, no missing samples |

I integrated the previously tested libraries into a single firmware sketch. The live OLED dashboard, serial CSV output, and final cold start, load power cycle, and ESP32 reset checks passed. The final program retains a direct read of the INA219 Calibration Register as a temporary workaround; no driver library modification or new dependency was introduced. The existing historical software configuration is retained.

See [P2.04 — Firmware Integration & CSV Data Logging](../learning/P2.04_Firmware_Integration/README.md) for the final sketch and results.

## Schematic Design & Verification (P3.01)

**Recorded:** December 29, 2026

| Item | Verified Configuration / Observation |
| :--- | :--- |
| KiCad | 10.0; Eeschema 10.0.9 recorded by exported netlist |
| Project | SmartBench_V1 carrier schematic |
| Verification | KiCad ERC and independent CLI ERC/netlist export |
| Result | 0 errors, 0 warnings; seven functional nets cross-checked |

The original KiCad 10.0 environment record is retained. No new software dependency was introduced. See [P3.01 — Formal Schematic Design](../learning/P3_PCB_Design/README.md) for the schematic and validation artifacts.

## PCB Layout & DRC Verification (P3.03)

**Recorded:** December 30, 2026

| Item | Verified Configuration / Observation |
| :--- | :--- |
| KiCad | 10.0; CLI version 10.0.9 |
| Project footprint library | `SmartBench.pretty`, registered in `fp-lib-table` using `${KIPRJMOD}` |
| Verification | PCB Editor GUI DRC; CLI DRC with zone refill and schematic parity |
| Result | 0 errors, 0 warnings, 0 unconnected items, 0 schematic parity issues |

No new software dependency was introduced. See [P3.03 — Dual-Layer PCB Layout](../learning/P3_PCB_Design/README.md) and the [DRC report](../learning/P3_PCB_Design/validation/drc_report.txt). The December 30 entry records the original layout checkpoint.

## Footprint Revision & Fabrication Preparation (P3.02–P3.05)

**Recorded:** January 2, 2027

| Item | Verified configuration / observation |
| :--- | :--- |
| KiCad | 10.0; Gerber and drill headers identify 10.0.9 |
| Project library | `SmartBench.pretty` |
| Library nicknames | `SmartBench` and `TerminalBlock_SmartBench`, both resolving to the same project-relative library |
| Verification | GUI ERC and DRC after footprint synchronization; Gerber and drill export |
| Result | 0 errors, 0 warnings, 0 unconnected items and 0 schematic parity issues; ignored checks retained |
| Fabrication workflow | Gerber X2 layers, Excellon PTH/NPTH drills, JLCPCB preview and order submission |

No new firmware library or MATLAB dependency was introduced. See [P3](../learning/P3_PCB_Design/README.md), the [final ERC report](../learning/P3_PCB_Design/validation/final_erc.rpt), and the [final DRC report](../learning/P3_PCB_Design/validation/final_drc.rpt).

## MATLAB Environment

- **Version:** MATLAB R2026b Update 3
- **License:** Academic
- **Additional toolbox:** Statistics and Machine Learning Toolbox

In section P4.01, I used MATLAB to develop and test a workflow for electrical calculations, data visualization, CSV processing, descriptive statistics, and measurement error analysis.

The P4.01 scripts were tested with Statistics and Machine Learning Toolbox installed.

<sub>*The toolbox was present in the tested environment. Its necessity for executing every analysis script has not been independently verified.*</sub>

## Compilation & Software Verification

### Compilation Warnings

During the dependency compilation check, I encountered
two `-Wnarrowing` warnings in `DFRobot_INA219.cpp:174`.

The warnings involved integer promotion when splitting a
`uint16_t` value into two `uint8_t` values.

Compilation completed successfully, and I left the
third-party library source code unchanged.

<sub>*Basic physical sensor operation was subsequently verified in P2.02. The effect of these historical compiler warnings on measurement behavior has not been independently established.*</sub>

### MATLAB Verification

- Electrical calculation using an example 5 V, 100 Ω load.
- Expected current: 0.05 A.
- Expected power: 0.25 W.
- Basic plotting completed successfully.
- P4.01 simulated data analysis completed successfully.

<sub>*The electrical values are theoretical examples and simulated data. Long-term offline MATLAB licensing has not been verified.*</sub>

### Development Tool Setup

Git, VS Code, and GitHub Desktop were successfully configured in section P0.01.