# P3.01 — Formal Schematic Design

*Translating the verified SmartBench prototype into a formal carrier PCB schematic.*

![Status](https://img.shields.io/badge/Status-Completed-2F81F7?style=flat-square)
![Software](https://img.shields.io/badge/Software-KiCad_10.0-475569?style=flat-square)
![Focus](https://img.shields.io/badge/Focus-PCB_Design-475569?style=flat-square)

**Development date:** December 29, 2026

I designed the formal schematic for SmartBench V1 based on the electrical interfaces frozen in [P2.05](../P2.05_Prototype_Acceptance/README.md). The design integrates the three core modules and includes input protection, optional pull-up resistors, decoupling capacitors, and test points.

> [!NOTE]
> At P3.01, the schematic, ERC, and logical net connections were verified. Final component selection, footprint fit, PCB layout, and physical hardware validation were pending at that stage. The later [P3.03 PCB layout](../P3.03_PCB_Layout/README.md) is digitally complete; physical verification remains pending.

## Development Objective

Before this stage, my PCB design experience was mainly limited to the simple LED circuit I completed during my initial [KiCad practice](../P0.03_KiCad_Practice/README.md). With the SmartBench breadboard prototype successfully verified, I wanted to translate the working circuit into a formal carrier PCB schematic and explore the additional design considerations involved in developing practical hardware.

## Project Files

| File | Description |
| :--- | :--- |
| [SmartBench_V1.kicad_pro](../../hardware/SmartBench_V1/SmartBench_V1.kicad_pro) | KiCad project |
| [SmartBench_V1.kicad_sch](../../hardware/SmartBench_V1/SmartBench_V1.kicad_sch) | Formal schematic |
| [Carrier PCB Pin Map](pin_map.md) | Reference designators, interfaces, and net assignments |
| [ERC report](validation/erc_report.txt) | Final electrical rules check |
| [Netlist](validation/netlist.xml) | Exported connectivity used for the final cross-check |

Open the project in KiCad 10.0 and launch the Schematic Editor to inspect the design. See the [development environment](../../docs/environment.md) for the project software configuration. The PCB file was an empty project scaffold at P3.01. The same project now contains the routed board documented in [P3.03](../P3.03_PCB_Layout/README.md).

## Development Process

### 1. Module Integration

I used KiCad's built-in ESP32-C3-DevKitM-1 symbol and generic four-pin connector symbols for the INA219 and OLED module interfaces. I checked the actual module pin labels because the power and ground positions on the INA219 and OLED connectors are reversed relative to one another.

| Net | U1 — ESP32-C3 | J1 — INA219 | J2 — OLED |
| :--- | :--- | :--- | :--- |
| 3V3 | 3V3 | Pin 1 — VCC | Pin 2 — VCC |
| GND | GND | Pin 2 | Pin 1 |
| I2C_SDA | GPIO4 | Pin 4 | Pin 4 |
| I2C_SCL | GPIO5 | Pin 3 | Pin 3 |

The verified 3.3 V shared I2C interface and independent load supply from P2.05 were retained.

### 2. Load Power & Protection

To make SmartBench flexible when connecting different DC supplies and external loads, I selected screw terminals for the power and measurement interfaces.

| Reference | Function |
| :--- | :--- |
| J3 | External DC input |
| J4 | External load output |
| J5 | INA219 measurement terminal interface |
| F1 | Series input fuse |

The INA219 module plugs into J1 for its I2C interface. Short wires will connect J5 to the module's existing measurement screw terminals. The proposed terminal pitch is 5.08 mm, pending physical component selection.

I added a series fuse between DC_IN+ and INA_IN+ as an additional protection measure against excessive current. Its preliminary rating is 500 mA; the exact part, time-current characteristics, resistance, and footprint are still to be reviewed.

> [!WARNING]
> The defined operating envelope remains 1–5 V DC with a current limit of no more than 250 mA. The 500 mA preliminary fuse rating does not provide a 250 mA current limit. The external supply must remain current-limited, and its positive rail must remain separate from the USB-powered MCU supply.

### 3. Optional I2C Pull-up Resistors

The shared I2C bus was successfully tested without extra pull-up resistors during [P2.01](../P2.01_ESP32_I2C/README.md). I reserved two optional pull-up locations to allow future adjustments to signal rise time without changing the initial assembly configuration.

| Reference | Value | Signal | Assembly |
| :--- | ---: | :--- | :--- |
| R1 | 4.7 kΩ | I2C_SDA | DNP |
| R2 | 4.7 kΩ | I2C_SCL | DNP |

Both resistors are connected to 3V3 and flagged **Do Not Populate**. Their footprints will remain on the carrier PCB. The precise pull-up topology of the attached modules has not been independently established.

### 4. Decoupling Capacitors

I explored how parasitic resistance and inductance in PCB traces, capacitive reactance, and rapid digital switching can affect the stability of a real power supply.

I added one 100 nF decoupling capacitor for each peripheral's 3.3 V supply interface.

| Reference | Value | Intended placement |
| :--- | ---: | :--- |
| C1 | 100 nF | Near the INA219 power pins |
| C2 | 100 nF | Near the OLED power pins |

Both capacitors are intended for normal assembly and connect between 3V3 and GND. Their physical placement was determined during P3.03. The final digital layout places C1 near J2 (OLED) and C2 near J1 (INA219); both remain connected between 3V3 and GND. The table above records the original P3.01 placement intention. The onboard decoupling configurations and the effect of the additional carrier capacitors remain to be verified.

### 5. Test Points

I added test points to seven key nets to make voltage measurements and future I2C troubleshooting more accessible.

| Reference | Net |
| :--- | :--- |
| TP1 | 3V3 |
| TP2 | GND |
| TP3 | I2C_SDA |
| TP4 | I2C_SCL |
| TP5 | LOAD_OUT+ |
| TP6 | DC_IN+ |
| TP7 | INA_IN+ |

Their final locations will be selected with probe access, module clearance, and trace routing in mind.

### 6. Final Schematic & ERC

I marked the unused ESP32 pins with No Connect flags and ran the electrical rules check. The first run reported one undriven power-input error on GND and eight unconnected wire endpoint warnings. I added a PWR_FLAG on the common ground net and addressed the wire endpoint warnings before the final check.

![Final SmartBench V1 schematic](figures/SmartBench_V1.svg)

<sub>*Final schematic exported directly from the saved KiCad project; the board layout was pending at the time of this schematic export.*</sub>

## Results & Validation

| Check | Result |
| :--- | :--- |
| ERC errors | 0 |
| ERC warnings | 0 |
| Functional nets cross-checked | 7 / 7 |
| P2.05 pin map consistency | Passed |
| DNP attributes | Verified in exported netlist |

The saved schematic was checked again with KiCad CLI, and the exported netlist was compared with the intended connections.

Four existing ignored ERC checks remain configured: single-use global labels, four-way junctions, SPICE model issues, and footprint-filter mismatches. Footprint compatibility will be reviewed in P3.02.

See the original [ERC report](validation/erc_report.txt) and [netlist](validation/netlist.xml). The netlist's source-path metadata was normalized to a repository-relative path for publication; all connectivity data was retained.

## Reflection & Next Steps

Through this stage, I gained my first practical experience incorporating fuse protection, DNP component locations, I2C pull-up resistors, decoupling capacitors, and test points into a PCB design.

One of my most important takeaways was realizing how many additional factors need to be considered when bringing an ideal circuit into a real hardware system. Circuit protection, power supply stability, debugging flexibility, and testability all play important roles in practical engineering design.

I was particularly interested in protection circuits and how hardware can be designed to handle unexpected operating conditions, such as excessive current. In future projects, I would like to develop the ability to anticipate potential hardware problems independently, evaluate different protection methods, and make appropriate design decisions based on their trade-offs.

Next, I will verify the component dimensions, select the remaining parts, and assign the footprints in P3.02.

## Related Documentation

- [Main README](../../README.md)
- [Development Environment](../../docs/environment.md)
- [Project Specification & Roadmap](../../docs/project_plan.md)
- [Technical References](../../docs/references.md)
- [P2.05 Prototype Pin Map](../P2.05_Prototype_Acceptance/pin_map.md)
- [P3.03 PCB Layout](../P3.03_PCB_Layout/README.md)