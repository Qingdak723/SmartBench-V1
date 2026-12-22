# Development Environment

*SmartBench V1 — P0.01 Environment Setup*

**Initial environment recorded:** December 18, 2026  
**Last updated:** December 22, 2026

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
| Adafruit SSD1306 | 2.5.18 |
| Adafruit GFX Library | 2.0.1 |
| Adafruit BusIO | 1.17.4 |
| Wire | Provided by the ESP32 core |

<sub>*Library functionality with physical hardware remains subject to module testing.*</sub>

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

<sub>*The effect of these warnings on physical sensor operation has not yet been evaluated.*</sub>

### MATLAB Verification

- Electrical calculation using an example 5 V, 100 Ω load.
- Expected current: 0.05 A.
- Expected power: 0.25 W.
- Basic plotting completed successfully.
- P4.01 simulated data analysis completed successfully.

<sub>*The electrical values are theoretical examples and simulated data. Long-term offline MATLAB licensing has not been verified.*</sub>

### Development Tool Setup

Git, VS Code, and GitHub Desktop were successfully configured in section P0.01.