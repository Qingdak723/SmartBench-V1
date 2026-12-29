# P2.01 — ESP32 & I²C Communication

*Hardware bring-up, communication fundamentals, and initial module integration.*

![Status](https://img.shields.io/badge/Status-Completed-2F81F7?style=flat-square)
![Hardware](https://img.shields.io/badge/Hardware-ESP32--C3-475569?style=flat-square)
![Communication](https://img.shields.io/badge/Communication-I%C2%B2C-475569?style=flat-square)

**Development Date:** December 26, 2026  
**Development Time:** Approximately 2 hours and 20 minutes

In this stage, I verified the physical operation of the ESP32-C3, explored the electrical and logical principles of I²C communication, and successfully connected the three core SmartBench modules through a shared I²C bus.

> [!NOTE]
> **Validation scope:** Basic MCU operation, GPIO output, I²C device detection, and shared-bus communication were verified. INA219 measurement performance and OLED display functionality remain pending. The onboard RGB LED issue is unresolved.

## Development Objective

Before this stage, I had completed several ESP32 programming and compilation exercises in P0.02. My Introduction to Electronics and Introduction to Computing courses had also introduced me to circuit analysis and digital systems. I had never systematically studied hardware communication protocols.

I wanted to verify my previous firmware exercises on physical hardware, understand I²C at both the electrical and logical levels, and establish communication between the ESP32-C3, INA219, and OLED.

## Development Environment

| Item | Configuration |
| :--- | :--- |
| IDE | Arduino IDE 2.3.11 |
| Development Board | ESP32-C3-DevKitM-1 V1.0 |
| Board Configuration | ESP32C3 Dev Module |
| USB-to-UART Bridge | CP2102N |
| USB-to-UART Driver | Silicon Labs CP210x VCP (installed version not recorded) |
| Serial Port | COM3 |
| Serial Baud Rate | 115200 |
| Communication Library | `Wire` |
| Diagnostic Library | Adafruit NeoPixel v1.16.0 |

<sub>*Full development environment and dependency information is maintained in [Development Environment](../../docs/environment.md). Adafruit NeoPixel was used for RGB troubleshooting; the I²C Scanner requires only the Arduino-ESP32 core and its Wire library.*</sub>

## Development Process

### 1. ESP32 Hardware Bring-Up

I connected the ESP32-C3 to my computer and used the exercises from [P0.02](../P0.02_ESP32_CPP/README.md) to verify firmware execution on physical hardware.

| Test | Result |
| :--- | :--- |
| USB connection and firmware upload | Passed |
| Serial communication | Passed |
| External LED on GPIO4 | Passed |
| GPIO8 digital voltage switching | Passed |
| Onboard RGB LED | Unresolved |

The Serial Test repeatedly produced the expected output of 5.20 V, 0.35 A, and 1.82 W. These were predefined simulation inputs used to verify program execution and serial output; physical sensor measurements were outside the scope of this test.

<!-- After adding the actual screenshot to figures/, uncomment:
![Serial Test output](figures/serial_test.webp)
<sub>*Serial output from the physical ESP32-C3 using simulated electrical values.*</sub>
-->

### 2. I²C Communication Fundamentals

I studied I²C by connecting its electrical behavior and digital logic to concepts I had previously encountered in my Introduction to Electronics and Introduction to Computing courses.

| I²C Concept | Connection to Previous Coursework |
| :--- | :--- |
| SDA and SCL | Binary data and clock synchronization |
| Open-drain output | NMOS switching behavior |
| Pull-up resistors | Circuit analysis and RC timing |
| Shared I²C bus | LC-3 global bus architecture |
| Device and register addresses | Address decoding and register access |
| START and STOP | Signal timing and edge detection |
| ACK and NACK | Communication control logic |
| Protocol states | Finite state machines |

I explored how an open-drain device can pull the signal LOW or release it, allowing a pull-up resistor to establish the HIGH level. I also examined how shared bus access is coordinated through device addressing, clock timing, and acknowledgment.

These connections helped me understand how electrical circuits and digital logic work together to support communication between physical devices.

### 3. Module Electrical Verification

Before establishing I²C communication, I checked the resistance between each module's signal lines and VCC with power disconnected. I then powered each module individually at 3.3 V, left its signal lines disconnected from the MCU, and measured the idle voltage levels.

| Measurement | INA219 | OLED |
| :--- | ---: | ---: |
| SDA/SCL-to-VCC resistance | Approx. 9.8 kΩ | Approx. 15 kΩ, fluctuating |
| VCC | Approx. 3.3 V | Approx. 3.3 V |
| SDA idle voltage | Approx. 3.3 V | Approx. 3.3 V |
| SCL idle voltage | Approx. 3.3 V | Approx. 3.3 V |

Both modules demonstrated idle levels consistent with the ESP32-C3 logic voltage. The subsequent prototype communication tests succeeded without additional external pull-up resistors.

<sub>*The resistance readings are preliminary in-circuit observations; the exact pull-up resistor values and topology have not been independently established. The INA219 measurement terminals remained disconnected during these checks.*</sub>

### 4. I²C Scanner Development

I developed an I²C Scanner using the Arduino `Wire` library and applied the address and acknowledgment mechanisms I had studied. The program scans the standard 7-bit device address range from `0x08` to `0x77`, identifies responding devices using the return value of `Wire.endTransmission()`, and reports their addresses in hexadecimal.

I initially wrote the loop using decimal address bounds and a Boolean return variable. I then corrected the address representation and retained the integer status code to support clearer decision-making and future debugging. This also introduced me to fixed-width integer types such as `uint8_t`, which represent hardware communication data explicitly.

```cpp
#include <Wire.h>

const int SDA_PIN = 4;
const int SCL_PIN = 5;
const int BAUD_RATE = 115200;

void setup() {
    Serial.begin(BAUD_RATE);
    Wire.begin(SDA_PIN, SCL_PIN);
    Wire.setClock(100000);
}

void loop() {
    Serial.println("Scanning I2C bus...");

    for (uint8_t address = 0x08; address <= 0x77; address++) {
        Wire.beginTransmission(address);
        uint8_t error = Wire.endTransmission();

        if (error == 0) {
            Serial.print("Device found at 0x");
            Serial.println(address, HEX);
        }
    }

    delay(5000);
}
```

**Quick Start:** Use the sketch above with the ESP32-C3 board configuration and a verified USB data connection. Connect the modules as described below while power is disconnected, upload the sketch, and open the Serial Monitor at 115200 baud. Each scan is followed by a five-second delay.

### 5. Individual & Shared-Bus Testing

I connected the INA219 and OLED individually to determine their actual I²C addresses. I then connected both modules to the same SDA and SCL lines through the breadboard.

| ESP32-C3 | INA219 | OLED |
| :--- | :--- | :--- |
| 3V3 | VCC | VCC |
| GND | GND | GND |
| GPIO4 | SDA | SDA |
| GPIO5 | SCL | SCL |

> [!WARNING]
> Disconnect USB power before changing wiring. Keep both signal lines at 3.3 V logic levels. Leave the INA219 measurement terminals disconnected for this communication-only test.

The shared-bus test repeatedly returned both device addresses:

```text
Scanning I2C bus...
Device found at 0x3C
Device found at 0x45
```

![First core module integration](figures/IMG_6588.webp)
<sub>*First physical integration of the ESP32-C3, INA219, and OLED on a shared I²C bus.*</sub>

![Shared-bus scan results](figures/shared_i2c_scan.png)
<sub>*Serial Monitor output from the shared-bus I²C scanner, repeatedly detecting the OLED (0x3C) and INA219 (0x45).*</sub>

## Challenges & Design Decisions

### USB Driver and Serial Communication

During the initial hardware bring-up, Windows detected the CP2102N USB-to-UART bridge but reported Error Code 28 because the required driver was missing.

I installed the official Silicon Labs CP210x VCP driver, which resolved the issue and enabled communication through COM3. I also encountered unreadable serial output, which was resolved by matching the Serial Monitor baud rate to the firmware configuration of 115200 baud.

### Onboard RGB LED Debugging

The onboard RGB LED remained white even though the firmware executed the intended color sequence.

| Debugging Method | Observation |
| :--- | :--- |
| Serial logging | Color sequence executed correctly |
| Reset and power cycling | LED behavior unchanged |
| `RGB_BUILTIN` configuration | LED behavior unchanged |
| Adafruit NeoPixel v1.16.0 | LED behavior unchanged |
| GPIO8 voltage measurement | Basic digital voltage switching verified |

The exact cause remains unresolved. The voltage test verified basic GPIO switching but did not verify the high-speed RGB control waveform. I continued with I²C development because the onboard RGB LED is peripheral to SmartBench's measurement functionality.

### I²C Pin Selection

I selected GPIO4 and GPIO5 for the prototype I²C bus to avoid sharing GPIO8 with the onboard RGB LED and to avoid the ESP32-C3 strapping pins GPIO2, GPIO8, and GPIO9.

The selected pins successfully supported individual and shared-bus communication at a configured clock frequency of 100 kHz. Final system pin assignments will be frozen during prototype acceptance in P2.05.

## Results & Validation

| Test | Result |
| :--- | :--- |
| ESP32 firmware upload | Passed |
| Serial communication | Passed |
| External LED control | Passed |
| GPIO8 digital voltage switching | Passed |
| Module idle voltage checks | Passed |
| INA219 address detection — `0x45` | Passed |
| OLED address detection — `0x3C` | Passed |
| Shared I²C bus scanning | Passed |
| Onboard RGB LED control | Unresolved |

**Verified Prototype Configuration**

| Parameter | Configuration |
| :--- | :--- |
| SDA | GPIO4 |
| SCL | GPIO5 |
| I²C clock frequency (configured) | 100 kHz |
| Logic supply voltage | Approx. 3.3 V |
| INA219 address (7-bit) | `0x45` |
| OLED address (7-bit) | `0x3C` |
| Additional external pull-up resistors | None |

<sub>*Repeated address acknowledgments confirm that both modules respond on the shared bus. Measurement performance, register-level sensor operation, OLED controller identity, and display functionality remain pending. No oscilloscope-based timing or long-duration bus stability validation was performed.*</sub>

## Reflection & Next Steps

This stage was particularly meaningful to me because I was able to connect concepts from my Introduction to Electronics and Introduction to Computing courses and see how they work together in a real hardware system. While learning I²C communication, I recognized many familiar concepts, including shared buses, clock signals, registers, finite state machines, MOSFETs, and pull-up resistors.

I found the I²C protocol especially interesting because of its similarities to the LC-3 architecture I studied in my computing course. Understanding how electrical circuits, digital logic, and communication protocols work together helped me see how individual hardware components achieve their intended functions. I expect this knowledge to be useful in many of my future hardware projects.

Another important milestone was integrating the ESP32-C3, INA219, and OLED for the first time since starting SmartBench. Successfully detecting both modules on the same I²C bus was an exciting step toward building a functional power monitor.

Next, I will independently verify the measurement functionality of the INA219 and the display functionality of the OLED.

> [!NOTE]
> **Follow-up — December 29, 2026 (P2.04):** The shared-bus configuration was subsequently reused successfully for [P2.04 integrated measurement and display](../P2.04_Firmware_Integration/README.md). At that stage, final pin assignments were still awaiting P2.05 acceptance.
>
> **Follow-up — December 29, 2026 (P2.05):** GPIO4/SDA, GPIO5/SCL, and the prototype supply and ground connections were confirmed in the [P2.05 pin map](../P2.05_Prototype_Acceptance/pin_map.md). Exact pull-up topology remains subject to P3 review.

## Related Documentation

- [Main README](../../README.md)
- [Development Environment](../../docs/environment.md)
- [Project Specification & Roadmap](../../docs/project_plan.md)
- [Technical References](../../docs/references.md)
- [P0.02 — ESP32 & C++ Fundamentals](../P0.02_ESP32_CPP/README.md)
- [P1.02 — Component Inspection](../P1.02_Component_Inspection/README.md)
- [P1.03 — Basic Electrical Testing & Power Supply Verification](../P1.03_Electrical_Testing/README.md)
- [P2.04 — Firmware Integration & CSV Data Logging](../P2.04_Firmware_Integration/README.md)
- [P2.05 — Prototype Acceptance & Interface Freeze](../P2.05_Prototype_Acceptance/README.md)
