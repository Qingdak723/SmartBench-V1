# Prototype Pin Map

*SmartBench V1 — Electrical interface baseline for P3.*

**Confirmed:** December 29, 2026 (P2.05)

## Module Connections

| Net | ESP32-C3 | INA219 | OLED |
| :--- | :--- | :--- | :--- |
| `3V3` | 3V3 | VCC | VCC |
| `GND` | GND | GND | GND |
| `I2C_SDA` | GPIO4 | SDA | SDA |
| `I2C_SCL` | GPIO5 | SCL | SCL |

| Measurement connection | Destination |
| :--- | :--- |
| DC supply positive | INA219 VIN+ |
| INA219 VIN− | Load positive |
| Load return | Common GND |
| DC supply negative | Common GND |

![Verified prototype electrical connections](figures/prototype_wiring.svg)

<sub>*Logical net connections for the breadboard prototype; physical connector positions are not represented.*</sub>

## Interface Parameters

| Parameter | Configuration |
| :--- | :--- |
| MCU | ESP32-C3-DevKitM-1 V1.0 |
| Sensor | DFRobot SEN0291 V2.1.0, INA219, R010 nominal 10 mΩ |
| Display | SSD1306-compatible 128 × 64 OLED |
| INA219 / OLED 7-bit addresses | `0x45` / `0x3C` |
| I²C clock | 100 kHz (configured) |
| Sampling interval | 500 ms |
| MCU power | USB |
| Load power | Independent current-limited DC supply |
| Designed load envelope | 1–5 V DC, ≤250 mA |

> [!WARNING]
> Keep the USB/MCU and load supply positive rails separate. Use a shared ground and verify the load wiring and current limit before powering the system.

The prototype signal and power interfaces are frozen. Physical pin numbering, connector orientation, pull-up topology, protection and footprint fit remain subject to P3 design review. P2.01 verified shared-bus operation without additional external pull-ups.

> [!NOTE]
> **Follow-up — December 29, 2026 (P3.01):** The formal carrier schematic retains these prototype electrical interfaces. The [Carrier PCB Pin Map](../P3.01_Formal_Schematic/pin_map.md) documents the actual schematic connector and test-point assignments, the preliminary input fuse, optional DNP pull-ups, and decoupling capacitors. Physical connector fit and hardware validation remain pending.

- [Prototype acceptance](README.md)
- [P2.04 integrated firmware](../P2.04_Firmware_Integration/README.md)
- [P1.02 mechanical dimensions](../P1.02_Component_Inspection/mechanical_dimensions.md)
- [Project specification](../../docs/project_plan.md)
