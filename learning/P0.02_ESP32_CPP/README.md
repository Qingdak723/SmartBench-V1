# P0.02 — ESP32 & C++ Fundamentals

Embedded firmware learning milestone for SmartBench V1, a DC power monitoring and analysis system.

## Scope

This milestone progresses from basic serial communication and GPIO control to a simulated wattmeter with four independently scheduled tasks. It covers C++ functions, scope and storage duration, parameter passing, formatted serial output, addressable RGB control, non-blocking scheduling with `millis()`, unsigned timer rollover, and shared measurement data.

**Validation scope:** compilation and code review only. No physical ESP32, INA219, OLED, or LED operation was verified during this milestone.

## Development environment

| Item | Configuration |
| --- | --- |
| IDE | Arduino IDE 2.3.11 |
| Target board | ESP32-C3-DevKitM-1 |
| Arduino board selection | ESP32C3 Dev Module |
| ESP32 board package | 4.0.0 (P0.01 environment baseline) |
| Serial baud rate | 115200 (for serial-enabled sketches) |
| Exercise GPIO | GPIO4 (external LED), GPIO8 (onboard addressable RGB) |

No additional sensor or display libraries are needed for these exercises. The GPIO choices are for the learning exercises, not the final PCB pin assignment.

## Files

| Sketch | Purpose |
| --- | --- |
| `P0_02_Serial_Test/P0_02_Serial_Test.ino` | Calculate power from example voltage/current and print formatted values |
| `P0_02_Blink_Test/P0_02_Blink_Test.ino` | Control an external LED using GPIO4 and blocking delays |
| `P0_02_RGB_Blink_Test/P0_02_RGB_Blink_Test.ino` | Cycle red, green, blue and off using the onboard RGB LED API |
| `P0_02_Multiple_Task_Test/P0_02_Multiple_Task_Test.ino` | Simulated wattmeter with independent sampling, reporting, display and LED tasks |

Detailed compilation and design notes are planned for separate documentation.

## Run

1. Open an individual sketch in Arduino IDE.
2. Select **ESP32C3 Dev Module** and click **Verify** to compile.
3. When the correct physical board and reviewed wiring are available, upload the sketch. For serial-enabled examples, set Serial Monitor to 115200 baud.

GPIO4 exercises require an external LED and appropriate current-limiting resistor. The RGB example is intended for the board's addressable GPIO8 LED. Verify the actual board before wiring or uploading.

## Implementation

### 1. Serial Test

The serial exercise calculates power from example inputs: 5.2 V × 0.35 A = 1.82 W. Formatted values are printed at a nominal interval of 1000 ms using `Serial.printf()` at 115200 baud.

<!-- TODO: Add expected serial output illustration.
![Expected serial output](figures/serial_output.svg)
-->

![Arduino IDE serial exercise compilation](figures/serial_compile.webp)

### 2. Blink Test

GPIO4 alternates HIGH and LOW every 500 ms using `digitalWrite()` and `delay()` (nominal 1 Hz, 50% duty cycle).

<!-- TODO: Add ideal GPIO waveform.
![Expected GPIO4 waveform](figures/gpio_blink_waveform.png)
-->

![Arduino IDE GPIO blink exercise compilation](figures/gpio_blink_compile.webp)

### 3. RGB Blink Test

The onboard addressable RGB LED is controlled using `rgbLedWrite()` on GPIO8. Red, green, blue and off each last one second, with an active channel value of 20.

<!-- TODO: Add RGB color sequence and logical channel timing illustrations.
![Expected RGB sequence](figures/rgb_color_sequence.svg)
![Expected RGB channel timing](figures/rgb_led_timing.svg)
-->

![Arduino IDE addressable RGB exercise compilation](figures/rgb_blink_compile.webp)

*The three screenshots above show successful compilation of the saved introductory sketches. These introductory exercises use blocking `delay()` calls.*

### 4. Multiple Task Test — Non-blocking simulated wattmeter

The final exercise uses cooperative scheduling in a single `loop()`. Each task has its own persistent timestamp; sampling updates the shared measurement values before the output tasks read them.

<!-- TODO: Add ideal task scheduling timeline.
![Ideal task scheduling timeline](figures/multitask_scheduling.png)
-->

| Task | Interval | Nominal rate | Scheduling method |
| --- | ---: | ---: | --- |
| Simulated sampling and power calculation | 100 ms | 10 Hz | C — preserve schedule, skip missed periods |
| Serial reporting | 1000 ms | 1 Hz | A — reset to current time |
| Simulated OLED display | 500 ms | 2 Hz | A — reset to current time |
| GPIO4 toggle | 250 ms | 4 toggles/s | A — reset to current time |

The data model retains voltage, current and power using static local variables. Current is generated from an integer counter (0–10) divided by 10.0, avoiding cumulative floating-point error in the reset condition. Unsigned elapsed-time subtraction keeps timing comparisons safe across a normal timer rollover.

The 0–1.0 A current range is **simulation only**. It is not the permitted physical load range (250 mA maximum). The practice uses 10 Hz sampling; the final SmartBench V1 design target is 2 Hz.

<!-- TODO: Add code-derived voltage, current and power waveforms.
![Simulated wattmeter waveforms](figures/multitask_measurements.png)
-->

### Expected serial output (simulation only)

Under ideal scheduling with no missed samples, the first two seconds would produce the following example. This is derived from the program logic, not captured hardware output.

```text
System Started
[OLED] Power: 2.50 W
[SERIAL] V: 5.00 V | I: 1.00 A | P: 5.00 W
[OLED] Power: 5.00 W
[OLED] Power: 2.00 W
[SERIAL] V: 5.00 V | I: 0.90 A | P: 4.50 W
[OLED] Power: 4.50 W
```

## Compilation results

Recorded from the latest compilation screenshots of the four saved sketches. All four compiled successfully.

| Exercise | Program storage (bytes) | Static RAM (bytes) | Evidence |
| --- | ---: | ---: | --- |
| Serial | 287,979 (21%) | 14,104 (4%) | Saved version |
| GPIO blink | 309,221 (23%) | 14,596 (4%) | Saved version |
| RGB blink | 280,595 (21%) | 14,332 (4%) | Saved version |
| Multiple task | 310,015 (23%) | 14,628 (4%) | Final exercise |

The application partition reported by the compiler is 1,310,720 bytes. The reported RAM budget is 327,680 bytes; static RAM usage does not represent total runtime memory consumption.

### Final exercise — compilation evidence

**Part 1 — Configuration, setup and persistent state (lines 1–28)**

![Multitask sketch part 1](figures/multitask_compile_1.webp)

**Part 2 — Sampling and task scheduling (lines 30–58)**

![Multitask sketch part 2](figures/multitask_compile_2.webp)

**Part 3 — Output tasks and helper functions (lines 43–71)**

![Multitask sketch part 3](figures/multitask_compile_3.webp)

The three screenshots record the final exercise's timing logic and compiler memory report with the ESP32-C3 board not connected. The final exercise passed the code-review and compilation checklist; physical execution remains unverified.

## Debugging and lessons learned

| Issue | Resolution |
| --- | --- |
| Variable shadowing | Assign to the existing persistent power variable instead of declaring a new local variable |
| Incorrect format specifiers | Use `%.2f` for two decimal places and write physical units as ordinary text |
| GPIO configuration | Separate pin direction (`OUTPUT`) from initial logic level (`LOW`) |
| Timer state | Refresh current time each loop and preserve previous timestamps across calls |
| Floating-point accumulation | Use an integer sample counter to control the simulation cycle |
| Missed intervals | Skip expired sampling periods rather than pretending to recover historical data |

## Limitations and next steps

- Verify physical GPIO, serial output, and timing once the board is available.
- Replace simulated sensor values and display output with INA219 and SSD1306 drivers.
- Measure real execution time, timing jitter and sampling behavior before selecting the production scheduling strategy.
- Retain the 2 Hz system target and the low-voltage, current-limited project scope.
