# P0.02 — ESP32 & C++ Fundamentals

*Embedded Firmware Development for SmartBench V1*

![Status](https://img.shields.io/badge/Status-Completed-2F81F7?style=flat-square)
![Platform](https://img.shields.io/badge/Platform-ESP32--C3-475569?style=flat-square)
![Validation](https://img.shields.io/badge/Validation-Compilation-475569?style=flat-square)

During this milestone, I developed four firmware exercises, progressing from basic serial communication and GPIO control to a simulated power monitoring program with independently scheduled tasks.

The final exercise establishes an initial firmware structure for SmartBench's future sensor sampling, data processing, display updates, and serial reporting.

> [!NOTE]
> **Validation scope:** Successful compilation and code review. Physical ESP32, INA219, OLED, and LED operation remain unverified.

## Development Objective

Before starting SmartBench, I had used Arduino in previous projects, mainly working with code provided by my teachers. I had limited experience writing and organizing a complete Arduino program independently.

Through this milestone, I wanted to become more comfortable with Arduino C++, understand how firmware controls hardware, and develop the programming foundation needed for SmartBench.

I started with small programming exercises and gradually integrated what I learned into a simulated version of the SmartBench firmware.

## Development Environment

| Item | Configuration |
| :--- | :--- |
| IDE | Arduino IDE 2.3.11 |
| Target board | `ESP32-C3-DevKitM-1` |
| Arduino board selection | `ESP32C3 Dev Module` |
| Serial baud rate | 115200 |
| GPIO exercises | GPIO4 and GPIO8 |

See the [Development Environment](../../docs/environment.md) for the complete software configuration and dependency versions.

<sub>*The GPIO assignments are specific to these exercises. Final SmartBench pin assignments will be determined during hardware integration.*</sub>

## Project Files

| Exercise | Purpose |
| :--- | :--- |
| [Serial Test](P0_02_Serial_Test/P0_02_Serial_Test.ino) | Electrical calculations and formatted serial output |
| [Blink Test](P0_02_Blink_Test/P0_02_Blink_Test.ino) | GPIO control and basic timing |
| [RGB Blink Test](P0_02_RGB_Blink_Test/P0_02_RGB_Blink_Test.ino) | Addressable RGB LED control |
| [Multiple Task Test](P0_02_Multiple_Task_Test/P0_02_Multiple_Task_Test.ino) | Non-blocking scheduling and simulated power monitoring |

### Quick Start

1. Open an individual sketch in Arduino IDE.
2. Select `ESP32C3 Dev Module` as the target board.
3. Click **Verify** to compile the program.

For future physical testing, verify the board model and wiring before uploading, including the appropriate current-limiting resistor for the external LED. Set the Serial Monitor to 115200 baud for serial-enabled exercises.

## Development Process

### 1. Serial Test

I started with a simple power calculation using predefined voltage and current values. This exercise helped me become familiar with the Arduino program structure, formatted serial output, and basic electrical calculations in C++.

I used `Serial.printf()` to organize the calculated electrical values into a readable output format.

| Parameter | Example Value |
| :--- | ---: |
| Voltage | 5.2 V |
| Current | 0.35 A |
| Calculated power | 1.82 W |
| Reporting interval | 1000 ms |

<sub>*These values are examples for software testing. They do not represent physical measurements or the permitted SmartBench load range.*</sub>

![Arduino IDE serial exercise compilation](figures/serial_compile.webp)

<sub>*Compilation evidence for the Serial Test.*</sub>

This exercise helped me establish a basic calculation and reporting structure that could later be used with real sensor measurements.

### 2. Blink Test

After working with serial output, I moved on to GPIO control. I wrote a basic LED blink program using `digitalWrite()` and `delay()` to understand how firmware controls a digital output over time.

During this exercise, I learned to configure GPIO direction, change its output state, and introduce timing into an Arduino program. I also used serial communication at 115200 baud to report `LED ON` and `LED OFF`, providing a way to observe program status during future hardware testing.

| Parameter | Configuration |
| :--- | :--- |
| Output pin | GPIO4 |
| HIGH duration | 500 ms |
| LOW duration | 500 ms |
| Expected frequency | 1 Hz |
| Expected duty cycle | 50% |
| Serial baud rate | 115200 |
| Serial messages | `LED ON` / `LED OFF` |

![Arduino IDE GPIO blink exercise compilation](figures/gpio_blink_compile.webp)

<sub>*Compilation evidence for the GPIO Blink Test.*</sub>

This exercise introduced me to the relationship between program timing and expected hardware behavior.

### 3. RGB Blink Test

I then experimented with controlling the addressable RGB LED through the ESP32 to explore another way of providing visual feedback.

Using `rgbLedWrite()`, I programmed a repeating red, green, blue, and off sequence. This gave me experience with a peripheral-specific API and introduced a potential way to indicate the operating status of SmartBench.

| Parameter | Configuration |
| :--- | :--- |
| RGB pin | GPIO8 |
| Color sequence | Red → Green → Blue → Off |
| Duration per state | 1000 ms |
| Active channel value | 20 |

![Arduino IDE addressable RGB exercise compilation](figures/rgb_blink_compile.webp)

<sub>*Compilation evidence for the RGB Blink Test. Physical LED operation remains unverified.*</sub>

The three introductory exercises use blocking `delay()` calls for timing control.

### 4. Multiple Task Test — Simulated Power Monitor

As I became more familiar with Arduino programming, I started considering the firmware requirements of SmartBench.

The system needs to manage sensor sampling, power calculations, display updates, serial reporting, and LED control at different time intervals. I experimented with `millis()` and developed a non-blocking scheduler that manages these operations within a single `loop()`.

#### Task Scheduling

Each task maintains its own timestamp and determines when it should run based on elapsed time.

| Task | Interval | Scheduling Strategy |
| :--- | ---: | :--- |
| Simulated sampling and power calculation | 100 ms | Method C — Preserve schedule and skip missed periods |
| Serial reporting | 1000 ms | Method A — Reset timestamp to current time |
| Simulated OLED output | 500 ms | Method A — Reset timestamp to current time |
| GPIO4 toggle | 250 ms | Method A — Reset timestamp to current time |

#### Scheduling Strategies

While developing the scheduler, I explored three different approaches to updating task timestamps and handling missed intervals.

| Method | Timestamp update | Trade-off |
| :--- | :--- | :--- |
| A — Reset to Current Time | `previousTime = now` | Simple to implement; delays can shift the task schedule |
| B — Increment by Interval | `previousTime += interval` | Maintains scheduled deadlines; overdue tasks may cause catch-up execution and additional load |
| C — Skip Missed Periods | `previousTime = now - (elapsed % interval)` | Preserves schedule alignment and skips expired periods; historical samples cannot be recovered |

I used Method C for simulated sampling to maintain schedule alignment and skip missed sampling periods. For serial reporting, simulated OLED updates, and LED control, I used Method A as a simpler scheduling approach.

<sub>*The suitability of these strategies for the final firmware will be evaluated during physical hardware testing.*</sub>

#### Simulated Measurement Data

To test the firmware structure before connecting physical sensors, I used a fixed voltage and a changing simulated current value.

The current is generated using an integer sample counter from 0 to 10. Voltage, current, and calculated power are retained between loop iterations using persistent variables.

The sampling task updates these shared values, which are then used by the output tasks.

| Parameter | Simulation Configuration |
| :--- | :--- |
| Voltage | 5.0 V |
| Current | 0–1.0 A |
| Sampling interval | 100 ms |
| Sampling rate | 10 Hz |

> [!NOTE]
> The 0–1.0 A current range is for software simulation only. The planned SmartBench V1 physical load range remains limited to 250 mA, with a target sampling rate of 2 Hz.

#### Expected Serial Output

Under ideal scheduling conditions with no missed samples, the first two seconds would produce output similar to the following example:

```text
System Started
[OLED] Power: 2.50 W
[SERIAL] V: 5.00 V | I: 1.00 A | P: 5.00 W
[OLED] Power: 5.00 W
[OLED] Power: 2.00 W
[SERIAL] V: 5.00 V | I: 0.90 A | P: 4.50 W
[OLED] Power: 4.50 W
```

<sub>*Expected output derived from the program logic. Physical serial output and OLED operation remain unverified.*</sub>

Through this exercise, I began to understand how different firmware operations can share measurement data while maintaining independent timing requirements.

## Challenges & Design Decisions

### Variable Scope and Persistent State

While developing the simulated power monitor, I encountered a variable shadowing issue when updating the calculated power value.

I resolved this by assigning the new value to the existing persistent variable. This helped me understand the importance of variable scope and how measurement values can be retained between loop iterations and shared across tasks.

### Blocking and Non-blocking Timing

The introductory exercises used `delay()` to control when operations occurred.

As I progressed to the multiple-task exercise, I learned how `millis()` could be used to check elapsed time and schedule different operations independently.

By giving each task its own timestamp, I developed a firmware structure that supports different task intervals within a single program.

### Floating-Point Accumulation

During the current simulation, I encountered the issue of cumulative floating-point error when repeatedly increasing a decimal value.

I changed the simulation to use an integer sample counter and calculate the current from that counter. This provided a more predictable way to control the simulation cycle.

### Timer Rollover

I used unsigned elapsed-time subtraction when comparing timestamps, allowing the timing checks to handle normal `millis()` rollover.

### Additional Debugging Notes

| Issue | Resolution |
| :--- | :--- |
| Incorrect format specifiers | Used `%.2f` to display values with two decimal places and added physical units as text |
| GPIO configuration | Separated pin direction (`OUTPUT`) from the initial logic level (`LOW`) |
| Timer state | Updated the current time during each loop iteration and retained previous timestamps |
| Missed sampling intervals | Preserved schedule alignment and skipped expired sampling periods using Method C |

## Results & Validation

All four saved firmware exercises compiled successfully.

| Exercise | Flash Usage | Static RAM Usage |
| :--- | ---: | ---: |
| Serial Test | 287,979 B (21%) | 14,104 B (4%) |
| Blink Test | 309,221 B (23%) | 14,596 B (4%) |
| RGB Blink Test | 280,595 B (21%) | 14,332 B (4%) |
| Multiple Task Test | 310,015 B (23%) | 14,628 B (4%) |

<sub>*Compilation results recorded from the latest saved sketches. Static RAM usage does not represent total runtime memory consumption.*</sub>

The final exercise passed the compilation and code-review checks and established an initial firmware structure for SmartBench.

### Final Exercise — Compilation Evidence

**Configuration, setup, and persistent state**

![Multitask sketch configuration](figures/multitask_compile_1.webp)

**Sampling and task scheduling**

![Multitask sketch scheduling](figures/multitask_compile_2.webp)

**Output tasks and helper functions**

![Multitask sketch output](figures/multitask_compile_3.webp)

<sub>*These screenshots document the final sketch and successful compilation. The physical ESP32 board was not connected during this validation stage.*</sub>

## Reflection

Through these four exercises, I became more familiar with writing Arduino programs independently and learned several functions and programming techniques that were new to me.

I also developed a better understanding of how firmware affects expected hardware behavior, particularly how program timing can influence the operation of different peripherals.

One of my biggest takeaways was understanding the difference between `delay()` and `millis()`. Moving from basic blocking delays to independently scheduled tasks helped me understand how multiple operations can be managed within a single Arduino program.

These exercises gave me a foundation for developing the SmartBench firmware and integrating physical sensors and displays in the next stage.

## Limitations & Next Steps

- Verify physical GPIO behavior, serial output, and timing.
- Replace simulated measurements with INA219 sensor readings.
- Replace simulated display output with the SSD1306 OLED driver.
- Review task timestamp initialization after sensor and display initialization to prevent unintended startup timing behavior.
- Measure actual execution time, timing jitter, and sampling behavior.
- Evaluate the scheduling strategies for the final 2 Hz acquisition system.

## Related Documentation

- [SmartBench V1 — Main README](../../README.md)
- [Development Environment](../../docs/environment.md)
- [Project Specification & Roadmap](../../docs/project_plan.md)
- [Technical References](../../docs/references.md)
