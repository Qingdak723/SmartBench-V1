# Mechanical Dimensions

*SmartBench V1 — P1.02 Component Inspection*

**Measurement dates:** December 25–26, 2026

> [!NOTE]
> Preliminary physical measurements taken before electrical testing. Center distances were estimated indirectly; instrument accuracy, repeatability, and final PCB fit have not yet been verified. All dimensions are in mm.

## Measurement Summary

| Module | PCB Dimensions | Key Mechanical Parameters |
| :--- | :--- | :--- |
| ESP32-C3 | 38.90 × 25.52 (L × W) | Calculated pin pitch: 2.534; row spacing: 22.92 |
| INA219 | 30.43 × 22.05 (L × W) | Hole spacing: 15.075; hole diameter: 3.07 |
| OLED | 27.12 × 27.69 (W × H) | Hole spacing: 23.335 horizontal, 23.87 vertical; pin pitch: 2.583; hole diameter: 2.37 |

The proposed ESP32-C3 footprint reference is the manufacturer's nominal 2.54 mm pin pitch and 22.86 mm row spacing. The proposed OLED connector pitch is 2.54 mm. Final fit remains subject to P3.02 verification.

## Measurement Methods

- **Pin center span:** outer span minus one pin width.
- **Mounting hole center span:** average of the outer and inner edge spans.
- **Pin pitch:** center span divided by the number of intervals (N − 1).

$$
d_{\mathrm{pin}}=d_{\mathrm{outer}}-w_{\mathrm{pin}}
$$

$$
d_{\mathrm{hole}}=\frac{d_{\mathrm{outer}}+d_{\mathrm{inner}}}{2}
$$

$$
p=\frac{d_{\mathrm{pin}}}{N-1}
$$

## ESP32-C3 Development Board

`ESP32-C3-DevKitM-1 V1.0` — 2 × 15 pins.

### Raw Measurements

| Parameter | Measured (mm) |
| :--- | ---: |
| Main PCB length | 38.90 |
| Main PCB width | 25.52 |
| Overall length (USB connector to antenna) | 45.11 |
| Header row outer span | 23.58 |
| First-to-last pin outer span | 36.13 |
| Single pin width | 0.66 |

<sub>*The initial D and E labels were transposed during reporting and corrected. All original readings are retained.*</sub>

### Calculated Dimensions and Manufacturer References

| Parameter | Calculation | Result (mm) | Nominal (mm) |
| :--- | :--- | ---: | ---: |
| Main PCB length | Direct measurement | 38.90 | 38.91 |
| Main PCB width | Direct measurement | 25.52 | 25.40 |
| Header row spacing | 23.58 − 0.66 | 22.92 | 22.86 |
| First-to-last pin span | 36.13 − 0.66 | 35.47 | 35.56 |
| Pin pitch | 35.47 / 14 | 2.534 | 2.54 |

<sub>*Module shield marking: MHN4. Exact ordering code remains unverified.*</sub>

## INA219 Power Monitoring Module

`DFRobot SEN0291 V2.1.0` — 2 mounting holes.

### Raw Measurements

| Parameter | Measured (mm) |
| :--- | ---: |
| PCB length | 30.43 |
| PCB width | 22.05 |
| Mounting hole outer span | 18.08 |
| Mounting hole inner span | 12.07 |
| Mounting hole inner diameter | 3.07 |
| PCB bottom edge to lower hole edge | 10.51 |
| Overall length | Approximately 30.43 |

<sub>*Overall length was estimated from the PCB outline because no appreciable connector protrusion was observed. Manufacturer nominal PCB size: 30.0 × 22.0 mm.*</sub>

### Calculated Dimensions

| Parameter | Calculation | Result (mm) |
| :--- | :--- | ---: |
| Mounting hole center spacing | (18.08 + 12.07) / 2 | 15.075 |
| Spacing cross-check (outer) | 18.08 − 3.07 | 15.01 |
| Spacing cross-check (inner) | 12.07 + 3.07 | 15.14 |
| PCB bottom edge to hole center | 10.51 + 3.07 / 2 | 12.045 |

<sub>*The cross-check results retain the observed measurement variation. Exact hole-to-edge offsets, mounting hardware and connector clearance remain pending verification.*</sub>

## OLED Display

0.96-inch four-pin I²C OLED — 4 mounting holes.

### Raw Measurements

| Parameter | Measured (mm) |
| :--- | ---: |
| PCB width | 27.12 |
| PCB height | 27.69 |
| Horizontal mounting hole outer span | 25.76 |
| Horizontal mounting hole inner span | 20.91 |
| Vertical mounting hole outer span | 26.14 |
| Vertical mounting hole inner span | 21.60 |
| Mounting hole inner diameter | 2.37 |
| First-to-last pin outer span | 8.39 |
| Single pin width | 0.64 |

### Calculated Dimensions

| Parameter | Calculation | Result (mm) |
| :--- | :--- | ---: |
| Horizontal mounting hole spacing | (25.76 + 20.91) / 2 | 23.335 |
| Vertical mounting hole spacing | (26.14 + 21.60) / 2 | 23.87 |
| First-to-last pin center span | 8.39 − 0.64 | 7.75 |
| Estimated pin pitch | 7.75 / 3 | 2.583 |

<sub>*The calculated pitch differs from the proposed standard 2.54 mm pitch by approximately 1.7%. Mating connector fit, hole-to-edge offsets, connector position, and display thickness remain pending verification.*</sub>

## Footprint Verification

During P3.02, I will:

- Confirm module orientation, pin numbering, and mating connector dimensions.
- Verify mounting hole offsets, board and connector heights, and mounting hardware.
- Check USB access, wire clearance, and ESP32-C3 antenna keepout against manufacturer guidance.
- Compare 1:1 printed footprints with the physical modules before PCB manufacturing.

<sub>*Calculated values preserve additional decimal places for traceability; these digits do not establish instrument accuracy. Footprint dimensions are not yet frozen.*</sub>

## References

- [P1.02 Component Inspection](README.md)
- [Main README](../../README.md)
- [Technical References](../../docs/references.md)
- [Espressif ESP32-C3-DevKitM-1 User Guide](https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32c3/esp32-c3-devkitm-1/user_guide.html)
- [Espressif ESP32-C3-DevKitM-1 PCB Dimension Drawing](https://dl.espressif.com/dl/schematics/PCB_ESP32-C3-DEVKITM-1_V1_20200915AA.pdf)
- [DFRobot SEN0291 Documentation](https://wiki.dfrobot.com/sen0291)
