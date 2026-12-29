# P2.03 — OLED Display

*SSD1306 display control and dynamic electrical data visualization.*

![Status](https://img.shields.io/badge/Status-Completed-2F81F7?style=flat-square)
![Display](https://img.shields.io/badge/Display-SSD1306-475569?style=flat-square)
![Platform](https://img.shields.io/badge/Platform-ESP32--C3-475569?style=flat-square)

**Development Date:** December 29, 2026

In this stage, I verified the OLED module and developed a dynamic display prototype for SmartBench.

> [!NOTE]
> **Validation scope:** Independent OLED operation was verified using simulated electrical data during P2.03. Live INA219 display integration was subsequently verified in P2.04.

## Development Objective

Before this stage, I had worked with basic LEDs but had limited experience with display-control code. I wanted to learn how to control an OLED and update electrical readings dynamically for SmartBench.

## Development Environment

| Item | Configuration |
| :--- | :--- |
| MCU | ESP32-C3 |
| Display | SSD1306 128 × 64 OLED |
| I2C address | `0x3C` |
| SDA / SCL | GPIO4 / GPIO5 |
| Library | U8g2 v2.36.19 |
| Buffer mode | Full Buffer |

<sub>*Full dependency and software information is maintained in the [Development Environment](../../docs/environment.md).*</sub>

## Project Files & Quick Start

| Sketch | Purpose |
| :--- | :--- |
| [Hello World](HelloWorld/HelloWorld.ino) | Static text display |
| [Dynamic Display](DynamicDisplay/DynamicDisplay.ino) | Simulated current and progress bar |
| [SmartBench Dashboard](SmartBenchDashboard/SmartBenchDashboard.ino) | Voltage, current, and power display prototype |

Connect the OLED to the ESP32-C3 using 3.3 V, GND, GPIO4 (SDA), and GPIO5 (SCL). Open a sketch in Arduino IDE, select ESP32C3 Dev Module, and upload with U8g2 installed.

## Development Process

### Experiment 1 — Hello World

I initialized the OLED using U8g2, displayed static text, and learned how the display buffer is cleared, drawn to, and transmitted to the screen.

```cpp
u8g2.clearBuffer();
u8g2.drawStr(0, 15, "Hello World!");
u8g2.sendBuffer();
```

![OLED Hello World test](figures/oled_hello_world.jpeg)

<sub>*Static text successfully displayed on the physical OLED module.*</sub>

### Experiment 3 — Dynamic Display

I applied the `millis()` scheduling method from P0.02 to update simulated current readings and a progress bar every 500 ms without using `delay()`.

### Experiment 4 — SmartBench Dashboard

I developed a three-row display prototype for voltage, current, and power, and encapsulated the rendering process in a separate function:

```cpp
void displayData(float voltage, float current, float power)
```

This structure will allow me to connect the display to INA219 measurement data during system integration.

![SmartBench OLED dashboard prototype](figures/oled_dashboard.jpeg)

<sub>*Physical OLED displaying simulated electrical readings. Some voltage characters are partially captured in the photograph.*</sub>

## Results & Validation

| Validation | Result |
| :--- | :--- |
| OLED initialization and text display | Passed |
| Dynamic numerical display and progress bar | Passed |
| 500 ms scheduled refresh | Passed |
| SmartBench dashboard prototype | Passed |

## Reflection & Next Steps

The most useful part of this stage for me was learning how to update a display dynamically. I learned how to refresh numbers and graphics at a defined interval and applied my earlier experience with `millis()` to a physical display. This provides a foundation for presenting real-time electrical readings in SmartBench.

> [!NOTE]
> **Follow-up — December 29, 2026 (P2.04):** I integrated `displayData()` with live INA219 readings and verified the dashboard with a physical resistive load. The 500 ms display interval was retained. See [P2.04](../P2.04_Firmware_Integration/README.md).

## Related Documentation

- [Main README](../../README.md)
- [Development Environment](../../docs/environment.md)
- [Project Specification & Roadmap](../../docs/project_plan.md)
- [Technical References](../../docs/references.md)
- [P0.02 — ESP32 & C++ Fundamentals](../P0.02_ESP32_CPP/README.md)
- [P2.01 — ESP32 & I2C Communication](../P2.01_ESP32_I2C/README.md)
- [P2.02 — INA219 Current & Power Monitoring](../P2.02_INA219/README.md)
- [P2.04 — Firmware Integration & CSV Data Logging](../P2.04_Firmware_Integration/README.md)
