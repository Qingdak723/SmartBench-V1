# P2.04 — Firmware Integration & CSV Data Logging

*Real-time power monitoring, integrated firmware, and experimental data acquisition.*

![Status](https://img.shields.io/badge/Status-Completed-2F81F7?style=flat-square)
![MCU](https://img.shields.io/badge/MCU-ESP32--C3-475569?style=flat-square)
![Firmware](https://img.shields.io/badge/Firmware-Integration-475569?style=flat-square)

**Completed:** December 29, 2026

In this stage, I integrated the ESP32-C3, INA219, and OLED into a functional SmartBench prototype capable of real-time power monitoring, dynamic display updates, and CSV data logging.

> [!NOTE]
> **Validation scope:** Basic system integration, short-term 2 Hz data acquisition, and final functional checks were completed. Formal calibration, independent measurement accuracy, and long-term stability testing remain pending.

## Development Objective

Before this stage, I had some experience integrating hardware modules through introductory engineering activities, where much of the code was provided. I had limited experience independently combining and modifying firmware for multiple hardware components.

I wanted to build on my previous experiments by developing an integrated firmware program that could acquire, process, display, and record real electrical measurements.

## Project Files & Quick Start

| File | Description |
| :--- | :--- |
| [P2.04_Integration.ino](P2.04_Integration/P2.04_Integration.ino) | Final integrated Arduino firmware |
| [P2.04_csv_data.csv](data/P2.04_csv_data.csv) | Original 30-second dynamic voltage measurement dataset |
| [figures/](figures/) | Prototype photographs and serial output screenshots |

The sketch uses `Wire`, `DFRobot_INA219`, and `U8g2`. See the [Development Environment](../../docs/environment.md) for software and library versions. Open the sketch in Arduino IDE, select `ESP32C3 Dev Module` and the available serial port, upload the firmware, and open Serial Monitor at 115200 baud.

With power disconnected, connect both modules to the ESP32-C3's 3.3 V logic supply, GND, GPIO4 (SDA), and GPIO5 (SCL). Connect a separate current-limited DC load supply through INA219 IN+ and IN−, then through the load resistor to the supply negative terminal. Establish a common ground and verify wiring before powering the system.

> [!WARNING]
> SmartBench V1 is limited to low-voltage DC operation (design target: 1–5 V, up to 250 mA). Keep the MCU and load supply positive rails separate. Disconnect power before changing wiring and use a current-limited load supply.

## Development Process

### Experiment 1 — INA219 & OLED Integration

I combined the INA219 measurement code from [P2.02](../P2.02_INA219/README.md) with the OLED dashboard developed in [P2.03](../P2.03_OLED/README.md).

Both modules communicate through the same I2C bus, allowing the ESP32-C3 to acquire electrical measurements and update the display using a shared communication interface.

| Parameter | Configuration |
| :--- | :--- |
| SDA / SCL | GPIO4 / GPIO5 |
| I2C Clock | 100 kHz (configured) |
| INA219 Address | `0x45` |
| OLED Address | `0x3C` |
| Sampling Interval | 500 ms |
| Test Load | 100 Ω / 5 W (nominal) |

I successfully replaced the previously simulated dashboard data with live INA219 bus-voltage and current measurements. The firmware calculates load power using their product. Changes in the external supply voltage were reflected in the displayed voltage, current, and power.

<p align="center">
  <img src="figures/integrated_prototype_voltage_current.jpeg" width="48%" alt="Integrated prototype displaying 4.97 V and 48.0 mA" />
  <img src="figures/integrated_prototype_power.jpeg" width="48%" alt="Integrated prototype displaying 238.5 mW" />
</p>

<sub>*Integrated breadboard prototype with a nominal 100 Ω load. The two original photographs capture complementary portions of the live display.*</sub>

### Experiment 2 — Fault Diagnosis & A/B Testing

During testing, I encountered the same intermittent measurement failure observed in P2.02. After cycling the external load supply, voltage readings recovered while current and power remained at zero until the ESP32 was reset. With the load supply off, the current reading fluctuated between −4 and −2 mA.

I implemented a function to read the INA219 Calibration Register (`0x05`) for diagnostic purposes. I observed a calibration value of 4096 before, during, and after the load power cycle when this additional read was enabled.

```cpp
void readCalibration() {
    Wire.beginTransmission(0x45);
    Wire.write(0x05);

    if (Wire.endTransmission(false) == 0 &&
        Wire.requestFrom(0x45, 2) == 2) {
        uint16_t calibration = Wire.read() << 8;
        calibration |= Wire.read();
    }
}
```

Interestingly, the measurement failure was no longer observed after adding this register-reading operation. I performed alternating A/B tests to investigate the behavior.

| Firmware Version | Trial 1 | Trial 2 |
| :--- | :--- | :--- |
| A — Without Register Reading | Failed | Failed |
| B — With Register Reading | Passed | Passed |

I retained the register-reading operation as a temporary firmware workaround. Its underlying mechanism remains unconfirmed. The final firmware retains the I2C read while omitting its diagnostic serial messages to keep the CSV stream clean. It does not automatically recalibrate or reinitialize the sensor in response to faults.

### Experiment 3 — CSV Data Logging

I developed a dedicated `logData()` function to format measurement data for serial output, including unit conversion from milliseconds, milliamperes, and milliwatts to seconds, amperes, and watts.

The CSV output follows the project-defined format:

```csv
time_s,voltage_V,current_A,power_W
```

![Initial CSV output with 500 ms intervals](figures/serial_csv_output.png)

<sub>*Initial serial CSV output using timestamps relative to MCU startup.*</sub>

I also implemented a Boolean flag to establish the first sample as the recording time reference while preserving the existing `millis()`-based sampling schedule.

```cpp
if (firstSample) {
    startTime = now;
    firstSample = false;
}

lastUpdate = now;
```

```cpp
float time = now - startTime;
logData(time, voltage, current, power);
```

This allowed the recorded timestamps to begin at zero and represent the actual elapsed recording time.

<p align="center">
  <img src="figures/relative_timestamp_output.png" width="560" alt="Relative timestamp CSV output from 0.000 to 10.000 seconds at 500 ms intervals" />
</p>

<sub>*Final relative timestamp output: 21 samples from 0.000 to 10.000 s. The leading startup character visible in the screenshots is excluded from the saved CSV.*</sub>

### Experiment 4 — Dynamic Voltage Response

I conducted a 30-second experiment with a 100 Ω resistive load, gradually decreasing and increasing the external supply voltage while recording live electrical measurements.

| Parameter | Measured Result |
| :--- | :--- |
| Recording Duration | 30 s |
| Recorded Samples | 61 |
| Sampling Interval | 0.500 s |
| Sampling Rate | 2 Hz |
| Missing Samples | 0 |
| Voltage Range | 2.225–5.021 V |
| Current Range | 19–49 mA |
| Calculated Power Range | 42.275–246.029 mW |

The original recorded data is available in [P2.04_csv_data.csv](data/P2.04_csv_data.csv) for subsequent analysis in MATLAB. The voltage range represents INA219-reported values; the 5.021 V reading does not revise the 5 V design limit or establish independent voltage accuracy.

The experiment verified that the integrated system could track changing electrical conditions and record consistently timed measurement data.

## Final Validation

| Test | Result |
| :--- | :--- |
| Integrated Hardware Cold Start | Passed |
| Live Voltage, Current, and Power Display | Passed |
| Load Supply Power Cycle | Passed |
| ESP32 Reset & Timestamp Restart | Passed |
| 2 Hz Sampling & CSV Output | Passed |

Formal calibration, independent accuracy validation, and extended stability testing will be conducted in later development stages. Final prototype acceptance and interface freezing were scheduled for P2.05.

> [!NOTE]
> **Follow-up — December 29, 2026 (P2.05):** Functional acceptance with 100 Ω and 47 Ω loads and electrical interface freezing were completed in [P2.05](../P2.05_Prototype_Acceptance/README.md). The firmware and its original measured CSV are retained unchanged. Formal validation remains scheduled for P6.

## Reflection

This stage gave me considerably more experience independently developing embedded firmware. Combining the previous experiments required me to understand how different code sections worked, modify their behavior, and resolve integration issues.

I gained a better understanding of function encapsulation, data types, register access, timing logic, and experimental data acquisition. The A/B testing process also helped me understand how controlled experiments can be used to investigate unexpected hardware behavior.

Writing and debugging the code myself reinforced my understanding of these concepts and gave me more confidence in developing firmware independently.

## Related Documentation

- [Main README](../../README.md)
- [Development Environment](../../docs/environment.md)
- [Project Specification & Roadmap](../../docs/project_plan.md)
- [Technical References](../../docs/references.md)
- [P2.01 — ESP32 & I2C Communication](../P2.01_ESP32_I2C/README.md)
- [P2.02 — INA219 Current & Power Monitoring](../P2.02_INA219/README.md)
- [P2.03 — OLED Display](../P2.03_OLED/README.md)
- [P4.01 — MATLAB Analysis](../P4.01_MATLAB_Practice/README.md)
- [P2.05 — Prototype Acceptance & Interface Freeze](../P2.05_Prototype_Acceptance/README.md)
