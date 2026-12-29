# P2.02 — INA219 Current & Power Monitoring

*Current sensing, register-level configuration, and hardware measurement testing.*

![Status](https://img.shields.io/badge/Status-Completed-2F81F7?style=flat-square)
![Sensor](https://img.shields.io/badge/Sensor-INA219-475569?style=flat-square)
![Platform](https://img.shields.io/badge/Platform-ESP32--C3-475569?style=flat-square)

**Development Date:** December 28, 2026  
**Development Time:** Approximately 2 hours

In this stage, I explored the working principles of the INA219, configured its measurement library on the ESP32-C3, and performed initial hardware measurements using a resistive load.

> [!NOTE]
> **Validation scope:** Basic voltage, current, and power reporting was verified, and a preliminary multimeter comparison was performed. An intermittent loss of calibration was also observed and a recovery method was verified. Formal calibration, independent accuracy validation, and long-term stability testing remain pending.

## Development Objective

Before this stage, I had no hands-on experience with current-sensing ICs and limited knowledge of ADCs and sensor registers. I wanted to understand how the INA219 measures electrical parameters and establish a reliable measurement foundation for SmartBench.

## Development Environment

| Item | Configuration |
| :--- | :--- |
| MCU | ESP32-C3-DevKitM-1 V1.0 |
| Arduino target | ESP32C3 Dev Module |
| Sensor | DFRobot SEN0291 INA219 |
| Shunt resistance | 10 mΩ (R010) |
| Library | DFRobot_INA219 v1.0.0 |
| I²C address | 0x45 |
| SDA / SCL | GPIO4 / GPIO5 |
| I²C clock (configured) | 100 kHz |
| Serial baud rate | 115200 |
| Test load | 47 Ω / 5 W |

<sub>*The I²C configuration follows the prototype configuration verified in [P2.01](../P2.01_ESP32_I2C/README.md). Full dependency and software information is maintained in the [Development Environment](../../docs/environment.md).*</sub>

## Development Process

### 1. INA219 Working Principles

I studied how the INA219 measures the voltage across a known shunt resistor, calculates current, and determines load power using the measured bus voltage.

| Concept | Key Relationship |
| :--- | :--- |
| Current sensing | $I=V_{shunt}/R_{shunt}$ |
| Load power | $P_{load}=V_{bus}I$ |
| Shunt power loss | $P_{shunt}=I^2R_{shunt}$ |
| Current measurement step | $\Delta I=\Delta V_{shunt}/R_{shunt}$ |

I also explored the trade-offs between measurement resolution, voltage drop, power loss, and maximum measurable current when selecting a shunt resistor. For the module's nominal 10 mΩ shunt and a 10 µV Shunt Voltage Register step, the corresponding nominal current step is 1 mA.

### 2. Register Configuration & Firmware

I examined the INA219 register map and studied how ADC measurements, calibration parameters, and internal digital processing produce current and power readings.

| Register | Address |
| :--- | :---: |
| Configuration | 0x00 |
| Shunt Voltage | 0x01 |
| Bus Voltage | 0x02 |
| Power | 0x03 |
| Current | 0x04 |
| Calibration | 0x05 |

#### Arduino Example — `getVoltageCurrentPower.ino`

I adapted DFRobot's [official Arduino example](https://github.com/DFRobot/DFRobot_INA219/blob/master/example/getVoltageCurrentPower/getVoltageCurrentPower.ino) to use the ESP32-C3 pins and I²C address verified in P2.01.

**Initialization excerpt**

```cpp
#include <Wire.h>
#include "DFRobot_INA219.h"

DFRobot_INA219_IIC ina219(&Wire, INA219_I2C_ADDRESS4);

const int SDA_PIN = 4;
const int SCL_PIN = 5;
const int BAUD_RATE = 115200;

void setup() {
    Serial.begin(BAUD_RATE);

    Wire.begin(SDA_PIN, SCL_PIN);
    Wire.setClock(100000);

    while (!ina219.begin()) {
        Serial.println("INA219 initialization failed");
        delay(2000);
    }
}
```

**Measurement excerpt**

```cpp
Serial.print(ina219.getBusVoltage_V(), 3);
Serial.println(" V");

Serial.print(ina219.getShuntVoltage_mV(), 3);
Serial.println(" mV");

Serial.print(ina219.getCurrent_mA(), 1);
Serial.println(" mA");

Serial.print(ina219.getPower_mW(), 1);
Serial.println(" mW");

delay(1000);
```

<sub>*Condensed excerpts of the adapted sketch; output labels and other formatting statements are omitted. The original example is by DFRobot (author: fengli), distributed under the MIT License. The test used a nominal one-second loop delay. This temporary test interval differs from SmartBench's final 2 Hz sampling target.*</sub>

Manual linear calibration was disabled during measurement tests. The library's default Calibration Register value of 4096 (0x1000) was later verified through direct I²C register access.

### 3. Hardware Measurement

I connected the INA219 to an external current-limited DC supply and a nominal 47 Ω resistive load. The ESP32-C3 powered the sensor's logic at 3.3 V through its USB-powered supply rail.

| Connection | Destination |
| :--- | :--- |
| ESP32-C3 3V3 / GND | INA219 VCC / GND |
| ESP32-C3 GPIO4 / GPIO5 | INA219 SDA / SCL |
| External supply positive | INA219 IN+ |
| INA219 IN− | 47 Ω load |
| Load return | External supply negative |
| External supply negative | INA219 measurement-terminal GND |

> [!WARNING]
> Disconnect all power before changing wiring. Keep the MCU and external load supply positive rails separate. Establish a common ground through the proper GND terminals; IN− is the load-side positive node.

I obtained initial voltage, current, and power readings, then repeated the tests after improving the physical connections.

![Initial 47-ohm load retest](figures/ina219_load_retest.webp)

<sub>*Serial Monitor output during the initial load retest after the temporary register diagnostic code was removed.*</sub>

## Challenges & Design Decisions

### Intermittent Connections

During initial testing, moving the temporary jumper-wire connections occasionally caused abnormal readings or communication failures.

I soldered the four I²C header pins onto the INA219 module and repeated the previous tests. The measurements became significantly more stable. The specific pin responsible for the earlier interruptions remains unconfirmed.

### Calibration Register Loss

I observed that switching the external load supply off and on occasionally caused Current and Power to report zero while both voltage readings remained available, even with the ESP32 connected to USB.

![Current and power reporting zero](figures/ina219_current_power_fault.webp)

<sub>*Observed measurement fault with plausible bus and shunt voltage readings and zero current and power outputs.*</sub>

I added the following read-only diagnostic to investigate Calibration Register 0x05:

```cpp
Wire.beginTransmission(0x45);
Wire.write(0x05);

if (Wire.endTransmission(false) == 0 &&
    Wire.requestFrom(0x45, 2) == 2) {

    uint16_t calibration = Wire.read() << 8;
    calibration |= Wire.read();

    Serial.print("Calibration Register: ");
    Serial.println(calibration);

} else {
    Serial.println("Register read failed");
}
```

During the fault, the register returned zero. Re-uploading the sketch restored its default register value of 4096 and normal measurement output. I subsequently reproduced the recovery by pressing the ESP32 reset button while keeping the wiring, load, and supply settings unchanged.

![Calibration register restored](figures/ina219_calibration_recovery.webp)

<sub>*Successful direct register read after reinitialization, accompanied by normal current and power reporting.*</sub>

The root cause of the register loss remains unresolved. Automatic fault detection and reinitialization may be considered during future firmware development.

## Results & Validation

### Zero-input Observation

After soldering the header pins, I recorded the following readings with the external load supply not applied:

| Parameter | Observed Value |
| :--- | ---: |
| Calibration Register | 4096 |
| Bus voltage (library output) | 0.001 V |
| Shunt voltage | −0.040 to −0.030 mV |
| Current | −4 to −3 mA |
| Power | 0.0 mW |

![Zero-input observation after soldering](figures/ina219_zero_input_retest.webp)

<sub>*The small apparent current warrants further zero-offset investigation. Input termination has not been independently confirmed for this observation. The earlier all-zero output occurred during unreliable temporary connections and was excluded as a confirmed baseline.*</sub>

### Preliminary Load Measurement

With a nominal 47 Ω load, the initial retest produced bus voltage readings of 4.949–4.957 V, shunt voltage readings of 1.040–1.050 mV, current readings of 104–105 mA, and hardware power readings of 520 mW.

After improving the header connections, I measured approximately 4.96 V across the load with a multimeter. I then placed the multimeter in series with the load for the current comparison.

| Parameter | INA219 | Reference DMM |
| :--- | ---: | ---: |
| Current range | 99–101 mA | 101.7–102.0 mA |
| Typical reading / range midpoint | 100 mA | 101.85 mA |
| Preliminary relative difference | 1.82% | — |

![INA219 readings with reference multimeter in series](figures/ina219_multimeter_comparison.webp)

<sub>*With the multimeter in series, the INA219 typically reported 100 mA and hardware power remained at 500 mW. The relative difference uses the typical INA219 reading and the midpoint of the observed reference range. It is a preliminary estimate based on observed readings; formal paired-sample analysis and independent accuracy validation remain pending.*</sub>

The preliminary current comparison falls within the planned 5% error target for this test condition. Formal calibration and independent validation across multiple loads remain scheduled for P6.

## Reflection & Next Steps

This stage helped me understand how a current-sensing IC converts physical electrical signals into digital measurement data. I developed a better understanding of ADCs, registers, measurement resolution, and the engineering trade-offs involved in shunt resistor selection.

The hardware troubleshooting experience was especially valuable. By combining circuit theory, soldering, register-level debugging, and repeated experiments, I was able to investigate actual measurement problems and verify a recovery method.

Next, I will verify the OLED module and prepare for integrated SmartBench firmware development.

> [!NOTE]
> **Follow-up — December 29, 2026 (P2.04):** During integrated firmware development, I reproduced the load-power-cycle measurement issue and compared versions with and without an additional read of the Calibration Register. A failed both trials and B passed both trials. I retained the read as a temporary workaround; the root cause remains unresolved. See [P2.04](../P2.04_Firmware_Integration/README.md).

## Related Documentation

- [Main README](../../README.md)
- [Development Environment](../../docs/environment.md)
- [Project Specification & Roadmap](../../docs/project_plan.md)
- [Technical References](../../docs/references.md)
- [P2.01 — ESP32 & I²C Communication](../P2.01_ESP32_I2C/README.md)
- [P1.03 — Basic Electrical Testing & Power Supply Verification](../P1.03_Electrical_Testing/README.md)
- [P2.04 — Firmware Integration & CSV Data Logging](../P2.04_Firmware_Integration/README.md)
