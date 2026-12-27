# P1.02 — Component Inspection

*Physical hardware inspection and mechanical preparation for SmartBench.*

![Status](https://img.shields.io/badge/Status-Completed-2F81F7?style=flat-square)
![Hardware](https://img.shields.io/badge/Hardware-Component%20Inspection-475569?style=flat-square)
![Mechanical](https://img.shields.io/badge/Focus-Mechanical%20Measurement-475569?style=flat-square)

**Development dates:** December 25–26, 2026

In this stage, I inspected the physical components received for SmartBench, confirmed their available specifications and interfaces, and collected mechanical dimensions for future PCB design.

The inspection covered the ESP32-C3 development board, INA219 power monitoring module, OLED display, load resistors, and prototyping materials.

> [!NOTE]
> This stage covers physical inspection and mechanical measurement. Electrical functionality, I²C communication, calibration, and measurement accuracy will be verified in later development stages.

## Development Objective

Before this stage, my experience with component inspection was limited to basic tasks such as checking product models. I had never measured the mechanical dimensions of electronic modules or collected physical parameters for PCB design.

My objective was to become familiar with the actual hardware used in SmartBench, verify its specifications, and collect the mechanical information required for prototyping and future carrier PCB design.

## Hardware Inspection

### ESP32-C3 Development Board

I inspected the development board, identified its major onboard components, and compared its mechanical dimensions with the manufacturer's documentation.

<table>
<tr>
<td width="42%" align="center"><img src="figures/esp32_front.jpeg" width="230" alt="ESP32-C3 development board front"></td>
<td valign="middle">
<strong>ESP32-C3-DevKitM-1 V1.0</strong><br>
Module: ESP32-C3-MINI-1<br>
USB interface: Micro-USB (CP2102N)<br>
Headers: 2 × 15, nominal 2.54 mm pitch<br>
<a href="figures/esp32_back.jpeg">Back view</a> · <a href="figures/esp32_module_marking.jpeg">Module marking</a>
</td>
</tr>
</table>

<sub>*The exact module ordering code remains pending further verification.*</sub>

### INA219 Power Monitoring Module

I identified the measurement terminals, I²C interfaces, address selection switch, and shunt resistor.

<table>
<tr>
<td width="42%" align="center"><img src="figures/ina219_front.jpeg" width="230" alt="DFRobot SEN0291 front"></td>
<td valign="middle">
<strong>DFRobot SEN0291 V2.1.0</strong><br>
Sensor: INA219<br>
Nominal shunt resistance: 10 mΩ (R010)<br>
Communication: I²C<br>
<a href="figures/ina219_back.jpeg">Back view</a>
</td>
</tr>
</table>

<sub>*The shunt resistor marking agrees with the manufacturer’s nominal specification.*</sub>

### OLED Display

I inspected the display, confirmed its four-pin interface arrangement, and measured its PCB and mounting holes.

<table>
<tr>
<td width="42%" align="center"><img src="figures/oled_front.jpeg" width="230" alt="OLED display front"></td>
<td valign="middle">
<strong>0.96-inch I²C OLED</strong><br>
Purchased specification: SSD1306, 128 × 64<br>
Pin order: GND, VCC, SCL, SDA<br>
<a href="figures/oled_back.jpeg">Back view</a>
</td>
</tr>
</table>

<sub>*At the time of inspection, controller identity, operating voltage compatibility, and I²C address remained pending functional verification.*</sub>

> [!NOTE]
> **Subsequent verification — December 26, 2026 (P2.01):** The INA219 and OLED acknowledged addresses `0x45` and `0x3C`, respectively, on the shared 3.3 V I²C prototype. See [P2.01](../P2.01_ESP32_I2C/README.md). OLED controller identity and display functionality, INA219 measurement functionality, and final pull-up configuration remain pending.

### Passive Components & Prototyping Materials

I checked the load resistors, current-limiting resistors, and materials needed for prototyping and soldering practice.

<table>
<tr>
<td width="42%" align="center"><img src="figures/load_resistors.jpeg" width="230" alt="Cement power resistors"></td>
<td valign="middle"><strong>Load resistors</strong><br>22 Ω, 47 Ω, 100 Ω, 220 Ω<br>5 W, ±5%</td>
</tr>
<tr>
<td align="center"><img src="figures/current_limiting_resistors.jpeg" width="230" alt="Through-hole current-limiting resistors"></td>
<td valign="middle"><strong>LED current-limiting resistors</strong><br>330 Ω, ¼ W, ±1%</td>
</tr>
<tr>
<td align="center"><img src="figures/prototyping_materials.jpeg" width="230" alt="Breadboard, perfboard, pin headers and LEDs"></td>
<td valign="middle"><strong>Prototyping materials</strong><br>Breadboards, perfboards, pin headers and red LEDs</td>
</tr>
<tr>
<td align="center"><img src="figures/wiring_materials.jpeg" width="230" alt="Jumper wires, USB cable, hook-up wires and test leads"></td>
<td valign="middle"><strong>Wiring materials</strong><br>Jumper wires, 22 AWG hook-up wire, USB and test leads</td>
</tr>
</table>

The received components were consistent with the planned hardware requirements for P1 and P2.


## Challenges & Design Decisions

### Indirect Measurement of Mechanical Dimensions

One challenge I encountered was measuring the center-to-center distances between pins and mounting holes. Since the centers were difficult to access directly, I used indirect measurement methods.

For pin spacing, I measured the distance between the outer edges of the pins and subtracted the width of an individual pin.

$$
d_{\mathrm{center}} = d_{\mathrm{outer}} - w_{\mathrm{pin}}
$$

For mounting holes, I measured both the outer and inner distances and calculated their average.

$$
d_{\mathrm{center}} = \frac{d_{\mathrm{outer}} + d_{\mathrm{inner}}}{2}
$$

These methods allowed me to estimate center-to-center distances using accessible physical edges and cross-check the measurement results.

### Relevance to PCB Design

I compared the measured dimensions of the ESP32-C3 development board with the manufacturer's nominal dimensions. The results were closely aligned, providing a useful reference for future footprint development.

Manufacturer specifications and physical measurements will be considered together when creating PCB footprints. Final mechanical compatibility will be checked through a 1:1 footprint comparison during P3.02.

## Results & Validation

| Module | Measured PCB Dimensions (Length × Width, or Height × Width) |
| :--- | :--- |
| ESP32-C3 | 38.90 × 25.52 mm |
| INA219 | 30.43 × 22.05 mm |
| OLED | 27.69 × 27.12 mm |

Detailed measurements, calculations, and footprint verification notes are available in [Mechanical Dimensions](mechanical_dimensions.md).



- [x] Physical module inspection
- [x] Hardware specification and interface identification
- [x] Mechanical dimension measurements
- [x] Prototyping material inspection
- [x] Comparison with available manufacturer specifications

<sub>*Mechanical measurements are preliminary inspection data. Final footprint fit and electrical performance have not yet been verified.*</sub>

## Reflection & Next Steps

This stage was my first experience collecting real hardware dimensions for PCB design. Through the inspection process, I gained a better understanding of how physical components, manufacturer documentation, and KiCad footprints are connected.

I also learned how indirect measurement methods can help solve practical measurement challenges. These measurements will support my future PCB design work and help me verify that the physical modules can be properly installed on the carrier board.

My next steps are to complete the tool and safety checks, practice soldering, and begin electrical testing of the individual modules.

## Related Documentation

- [Main README](../../README.md)
- [Development Environment](../../docs/environment.md)
- [Project Specification & Roadmap](../../docs/project_plan.md)
- [Technical References](../../docs/references.md)
