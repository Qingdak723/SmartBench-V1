# P0.03 — KiCad PCB Design Practice

*Two-Layer LED PCB — PCB Design & Manufacturing Preparation*

![Status](https://img.shields.io/badge/Status-Completed-2F81F7?style=flat-square)
![PCB](https://img.shields.io/badge/PCB-2_Layers-475569?style=flat-square)
![EDA](https://img.shields.io/badge/EDA-KiCad-E84A27?style=flat-square)

During this milestone, I designed a simple two-layer LED PCB in KiCad to become familiar with the PCB development workflow before designing the hardware for SmartBench V1.

The exercise covers schematic capture, footprint assignment, component placement, routing, ground plane design, design verification, and manufacturing file generation.

> [!NOTE]
> **Validation scope:** Digital PCB design and manufacturing file inspection completed.
>
> The board has not been fabricated, assembled, or electrically tested.

## Development Objective

My first exposure to KiCad was through a university workshop. Due to the limited time and fast pace of the session, I mainly followed the instructor's steps and had little time to explore the purpose of each operation.

For SmartBench, I wanted to revisit KiCad at my own pace and develop a better understanding of the PCB design process.

I chose a simple LED circuit because it was already familiar to me from my high school Arduino projects and Introduction to Electronics labs. Working with a familiar circuit allowed me to focus on learning schematic capture, footprint assignment, PCB layout, and manufacturing file generation.

## Circuit Design

### Components & Footprints

| Reference | Component | Value | Footprint |
| :--- | :--- | :--- | :--- |
| J1 | 2-pin power connector | 5 V / GND | `PinHeader_1x02_P2.54mm_Vertical` |
| R1 | Resistor | 330 Ω | `R_Axial_DIN0207_L6.3mm_D2.5mm_P7.62mm_Horizontal` |
| D1 | Red LED | Red | `LED_D5.0mm` |

<sub>*Footprints are recorded from the digital design review. Actual component dimensions will need to be verified before fabrication and assembly.*</sub>

### Schematic

![LED circuit schematic](images/schematic.png)

<sub>*KiCad schematic of the 5 V LED practice circuit.*</sub>

## PCB Design

### Board Specifications

| Parameter | Design Specification |
| :--- | :--- |
| Board dimensions | 20.0 × 18.5 mm |
| Board thickness | 1.6 mm |
| Copper layers | 2 |
| Component mounting | Through-hole (THT) |
| Front copper trace width | 0.2 mm |
| Ground plane | `B.Cu` |
| Ground plane clearance | 0.5 mm |
| Thermal relief spoke width | 0.5 mm |
| Plated through-holes | 6 |

<sub>*Digital design specifications recorded during the design review. Fabricated board dimensions and electrical performance remain unverified.*</sub>

### PCB Layout

I placed the through-hole components, routed the electrical connections on the front copper layer (`F.Cu`), and created a ground plane on the back copper layer (`B.Cu`).

I used 45-degree trace routing, defined the board outline, and added component silkscreen and thermal relief connections.

![PCB layout](images/pcb_layout.png)

<sub>*Two-layer PCB layout showing component placement, routed traces, and the ground plane.*</sub>

### 3D Visualization

**Front view**

![PCB 3D front view](images/pcb_3d_front.png)

**Back view**

![PCB 3D back view](images/pcb_3d_back.png)

<sub>*KiCad-generated 3D models of the digital PCB design. These are design visualizations.*</sub>

## Key Design Decisions & Takeaways

### Power Flags and Electrical Rules Check

I used `PWR_FLAG` symbols to identify the externally supplied 5 V and GND nets connected through J1 for KiCad's electrical rules checker.

This helped me understand how schematic electrical pin types influence ERC and why externally powered nets may require a power flag when the source is connected through passive pins.

### Component Polarity and Pin Identification

During footprint assignment and PCB layout, I checked the pin mapping of the power connector and LED.

The square pads identify pin 1 of these particular footprints: the 5 V connection on J1 and the cathode connection on D1. This helped me understand how footprint markings can support component orientation during manual assembly.

### Ground Plane and Thermal Relief

I used the back copper layer as a ground plane and connected the grounded through-hole pads using thermal reliefs.

This introduced me to copper clearance settings, ground connections, and the relationship between PCB layout and practical soldering requirements.

## Design Verification

| Check | Result |
| :--- | :--- |
| Electrical Rules Check (ERC) | Passed |
| Design Rules Check (DRC) | Passed |
| DRC errors | 0 |
| DRC warnings | 0 |
| Unconnected items | 0 |
| Schematic-PCB consistency | Passed |
| Gerber layer inspection | Passed |
| Drill alignment inspection | Passed |

![KiCad DRC results](images/drc_result.png)

<sub>*Digital design verification results recorded in KiCad. Physical manufacturing quality and electrical performance remain unverified.*</sub>

## Manufacturing Files

I exported the manufacturing files and inspected them using KiCad Gerber Viewer.

The [gerbers/](gerbers/) directory contains:

- Front and back copper layers
- Front and back solder mask layers
- Front and back silkscreen layers
- Board outline
- Gerber job file
- PTH and NPTH drill files

This exercise gave me experience preparing and inspecting PCB fabrication outputs, including the relationship between copper layers, component pads, and drill locations.

<sub>*The manufacturing files were visually inspected. Fabrication acceptance and physical board testing remain pending.*</sub>

## Reflection & Next Steps

Working through the PCB design process at my own pace gave me time to explore KiCad's tools and understand their purposes and how they connect throughout the design workflow.

I became more familiar with the relationship between schematic symbols, physical footprints, component placement, copper routing, design verification, and manufacturing files.

Completing this exercise independently gave me a stronger foundation for designing the SmartBench PCB. For the formal design in P3, I will need to apply these fundamentals to a more complex system and consider additional hardware requirements.

### Preparation for P3

- Confirm physical module dimensions and connector spacing during hardware preparation.
- Verify component footprints against physical measurements.
- Evaluate power trace widths for the planned load current of up to 250 mA, considering copper thickness, temperature rise, and manufacturing constraints.
- Review ESP32-C3 antenna clearance requirements for the selected development board and carrier PCB.
- Perform ERC, DRC, and manufacturing file inspection before fabrication.

<sub>*The 0.2 mm trace width used in this LED practice circuit is a recorded design parameter. Trace widths for SmartBench will be evaluated based on its own electrical and manufacturing requirements.*</sub>

## Related Documentation

- [SmartBench V1 — Main README](../../README.md)
- [Development Environment](../../docs/environment.md)
- [Project Specification & Roadmap](../../docs/project_plan.md)
- [Technical References](../../docs/references.md)
