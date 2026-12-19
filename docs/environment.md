# Development environment (P0.01)

Recorded 2026-12-18 from software setup and compilation evidence.

| Tool | Version |
|---|---|
| OS | Windows 11 |
| KiCad | 10.0 |
| Arduino IDE | 2.3.11 |
| ESP32 board package | 4.0.0 |
| MATLAB | R2026b Update 3 (academic) |
| Git | 2.56.1.windows.2 |
| VS Code | 1.151.1 x64 |
| GitHub Desktop | 4.0.1 x64 |

Arduino target: ESP32C3 Dev Module. Git default branch: `main`; editor: `code --wait`.

| Arduino dependency | Version |
|---|---|
| DFRobot_INA219 | 1.0.0 |
| Adafruit SSD1306 | 2.5.18 |
| Adafruit GFX Library | 2.0.1 |
| Adafruit BusIO | 1.17.4 |
| Wire | Provided by ESP32 core |

## Offline/compile checks

- Basic sketch: flash 258,421 B (19%), static RAM 13,800 B (4%).
- Include-only dependency check: flash 298,055 B (22%), static RAM 14,880 B (4%).
- Online and offline compilation reported successful.
- DFRobot_INA219.cpp:174 emitted two `-Wnarrowing` warnings involving integer promotion when splitting a uint16_t into two uint8_t values; no compilation error. Third-party library left unchanged. Hardware effects remain untested.
- MATLAB: example calculation (5 V/100 Ω = 0.05 A; 0.25 W) and plotting successful; offline restart and `2+2` successful. These are example computations, not physical measurements; long-term offline licensing was not verified.
- Git, VS Code and GitHub Desktop setup completed. No repository commit/push was recorded at this point.

## Reproduction

Install the recorded Arduino IDE and ESP32 board package, choose ESP32C3 Dev Module, install the specified dependency versions, and verify the relevant sketch. Hardware upload, I²C communication and sensor measurements are deferred to P2.

