# Carrier PCB Pin Map

*SmartBench V1 — P3.01 schematic connection baseline.*

**Verified:** December 29, 2026 (logical netlist)

## Module Connections

| Net | U1 — ESP32-C3-DevKitM-1 | J1 — INA219 | J2 — OLED |
| :--- | :--- | :--- | :--- |
| 3V3 | Pins 2, 3 | 1 — VCC | 2 — VCC |
| GND | Pins 1, 6, 8, 12, 15, 16, 19, 24, 27, 30 | 2 — GND | 1 — GND |
| I2C_SDA | Pin 20 — GPIO4 | 4 — SDA | 4 — SDA |
| I2C_SCL | Pin 21 — GPIO5 | 3 — SCL | 3 — SCL |

The MCU's 5 V pins (13 and 14) and remaining unused signal pins are intentionally left without carrier-board connections. Header mating was checked during P3.02; verify module orientation and actual fit before assembly.

## Load Power Connections

| Connector | Pin 1 | Pin 2 | Pin 3 |
| :--- | :--- | :--- | :--- |
| J3 — DC_IN | DC_IN+ | GND | — |
| J4 — LOAD_OUT | LOAD_OUT+ | GND | — |
| J5 — INA219_POWER | LOAD_OUT+ (module IN−) | GND | INA_IN+ (module IN+) |

Connect the J5 screw terminal to the corresponding labels on the INA219 module using short wires.

Current path: DC_IN+ → F1 → INA_IN+ → INA219 module IN+ → onboard shunt → module IN− → LOAD_OUT+ → external load → common GND.

## Carrier Components

| Reference | Value / function | Connected nets | Assembly |
| :--- | :--- | :--- | :--- |
| F1 | 500 mA (preliminary) | DC_IN+ / INA_IN+ | 500 mA design rating; exact part characteristics pending |
| R1 | 4.7 kΩ | 3V3 / I2C_SDA | DNP |
| R2 | 4.7 kΩ | 3V3 / I2C_SCL | DNP |
| C1 | 100 nF | 3V3 / GND | Populate |
| C2 | 100 nF | 3V3 / GND | Populate |

## Test Points

| Reference | Net |
| :--- | :--- |
| TP1 | 3V3 |
| TP2 | GND |
| TP3 | I2C_SDA |
| TP4 | I2C_SCL |
| TP5 | LOAD_OUT+ |
| TP6 | DC_IN+ |
| TP7 | INA_IN+ |

> [!WARNING]
> MCU power is provided by USB. The external load supply must be independently current-limited to no more than 250 mA and operate within the 1–5 V DC design envelope. Share ground and keep the positive supply rails separate. The fuse is an additional precaution, not a substitute for current limiting. Physical connections, protection effectiveness, and footprint fit remain pending.

- [P3 PCB Design](README.md)
- [P2.05 Prototype Pin Map](../P2.05_Prototype_Acceptance/pin_map.md)
- [Project Specification](../../docs/project_plan.md)
- [Verified Netlist](validation/netlist.xml)