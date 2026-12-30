# P3.03 — Dual-Layer PCB Layout

*Transforming the formal SmartBench schematic into a two-layer carrier PCB.*

![Status](https://img.shields.io/badge/Status-Layout_Complete-2F81F7?style=flat-square)
![Software](https://img.shields.io/badge/Software-KiCad_10.0-475569?style=flat-square)
![Hardware](https://img.shields.io/badge/Hardware-2_Layer_PCB-475569?style=flat-square)

**Development date:** December 30, 2026

I developed the SmartBench V1 carrier PCB from the [formal schematic](../P3.01_Formal_Schematic/README.md), completing component placement, two-layer routing, ground-plane design, silkscreen labeling, and design rule checks.

> [!NOTE]
> The digital PCB layout and enabled DRC checks are complete. Final footprint fit, physical assembly clearances, and the manufacturing design review remain pending. The board has not been manufactured or electrically tested.

## Development Objective

My previous PCB design experience was mainly limited to the simple LED board I created during my [initial KiCad practice](../P0.03_KiCad_Practice/README.md). SmartBench gave me my first opportunity to independently complete a PCB layout for my own hardware project. I wanted to understand how component placement, electrical connections, and physical constraints influence the design of a practical carrier board.

## Project Files

| File | Description |
| :--- | :--- |
| [KiCad project](../../hardware/SmartBench_V1/SmartBench_V1.kicad_pro) | Project settings and design rules |
| [Formal schematic](../../hardware/SmartBench_V1/SmartBench_V1.kicad_sch) | Circuit and net assignments |
| [PCB layout](../../hardware/SmartBench_V1/SmartBench_V1.kicad_pcb) | Routed two-layer carrier board |
| [Custom footprint library](../../hardware/SmartBench_V1/SmartBench.pretty/) | Project-specific fuseholder footprint |
| [Footprint library table](../../hardware/SmartBench_V1/fp-lib-table) | Project-relative library configuration |
| [DRC report](validation/drc_report.txt) | Verification of the saved board |

Open the KiCad project with KiCad 10.0 and launch PCB Editor to inspect the board. The [development environment](../../docs/environment.md) documents the full software configuration.

## Development Process

### 1. Component Placement

I iterated on the component arrangement based on module dimensions, wiring relationships, probe access, and mounting requirements. The resulting layout places the ESP32-C3 on the left, the OLED and INA219 interfaces in the center, and the fuse and load terminals on the right. Four M3 mounting holes are positioned near the corners.

The board outline is 95 × 85 mm. The preliminary module envelopes are represented by drawing-layer rectangles; their exact fit and connector offsets still require physical verification.

![Component placement and initial routing](figures/component_placement.webp)

<sub>*Intermediate layout showing the functional regions and the first completed load-path connections.*</sub>

### 2. Design Rules & Net Classes

I assigned different net classes to the I2C signals, logic supply, and load path to establish appropriate default routing widths.

| Net Class | Track Width | Clearance | Assigned Nets |
| :--- | ---: | ---: | :--- |
| Default | 0.25 mm | 0.20 mm | I2C_SDA, I2C_SCL |
| Power | 0.50 mm | 0.20 mm | 3V3, GND |
| Load | 0.80 mm | 0.20 mm | DC_IN+, INA_IN+, LOAD_OUT+ |

The via diameter and drill diameter are 0.80 mm and 0.40 mm, respectively. These are the configured routing defaults; selected connections use different widths. The saved board uses 0.80 mm for the main positive load traces, 0.50 mm for the direct GND return, and 0.25 mm for the load test-point branches.

### 3. Dual-Layer Routing

I routed the positive load path first, followed by the ground return, 3.3 V supply, I2C signals, and seven test points.

| Network | Primary Copper Layer |
| :--- | :--- |
| Positive load path | F.Cu |
| Direct ground return | B.Cu |
| 3V3 | F.Cu |
| I2C_SCL | F.Cu |
| I2C_SDA | B.Cu |

I used vias to connect traces across copper layers and took advantage of plated through-hole pads when changing layers at existing component connections.

> [!WARNING]
> The operating envelope remains 1–5 V DC with an external supply current limit of no more than 250 mA. The preliminary 500 mA fuse does not replace this limit. The load supply positive rail must remain separate from the USB-powered MCU supply.

### 4. Ground Plane

I created a ground copper zone on B.Cu and learned how clearance, minimum copper width, thermal relief, and island removal influence the resulting plane.

| Zone Setting | Design Value |
| :--- | ---: |
| Clearance | 0.30 mm |
| Minimum copper width | 0.25 mm |
| Thermal relief gap | 0.30 mm |
| Thermal spoke width | 0.50 mm |

![Ground plane during layout](figures/ground_plane.webp)

<sub>*Initial filled GND zone with clearance around the other nets; the remaining connections were completed afterward.*</sub>

### 5. Silkscreen & 3D Visualization

I added the project name and revision, reference designators, power-terminal polarity, interface pin labels, and test-point net names. I also used different 3D viewing angles to check label readability and the orientation of the screw-terminal openings.

![PCB front view](figures/pcb_front.webp)

<sub>*Final front-view preview after silkscreen adjustments.*</sub>

![PCB perspective view](figures/pcb_perspective.webp)

<sub>*Perspective view showing the connector openings and mounting holes.*</sub>

![PCB back view](figures/pcb_back.webp)

<sub>*Back of the two-layer carrier PCB, including exposed through-hole pads and traces beneath the solder mask.*</sub>

Some module and custom footprint models are absent from the preview. R1 and R2 are reserved as DNP pull-ups for the initial assembly. The rendering does not establish physical fit.

## Challenges & Design Decisions

### Component Placement and Routing Trade-offs

I found that component placement and routing are closely related. As I began connecting the components, I encountered limited routing space and intersections with existing traces. I adjusted component and test-point positions, tried different trace paths, and used both copper layers to improve the layout.

After routing the 3.3 V and SCL networks, part of the front routing area was already occupied. I routed most of SDA on the back layer and kept the SDA test-point branch on the front. This gave me practical experience making routing trade-offs and solving connection problems as the layout developed.

![SDA routing on the back layer](figures/sda_routing.webp)

<sub>*SDA primarily routed on B.Cu, with the TP3 branch on F.Cu.*</sub>

## Results & Validation

| Parameter | Result |
| :--- | :--- |
| Board dimensions | 95 × 85 mm |
| Copper layers | 2 |
| Mounting holes | 4 |
| Test points | 7 |
| DRC errors | 0 |
| DRC warnings | 0 |
| Unconnected items | 0 |
| Schematic parity issues | 0 |
| Ignored check | Tuning profile track geometries |

![Final DRC](figures/final_drc.webp)

<sub>*Final GUI DRC after completing the silkscreen. The saved board was also checked with KiCad CLI using zone refill and schematic parity; see the [DRC report](validation/drc_report.txt).*</sub>

The electrical connectivity and enabled design rules passed digital verification. Physical component fit, fuseholder dimensions, screw-terminal pitch, mechanical clearances, fabrication review, and assembled-board performance remain pending.

## Reflection & Next Steps

This was my first time independently completing a full PCB layout for a personal hardware project. I learned how component placement can simplify routing and how to use different copper layers when the available routing space becomes limited. Working through these constraints helped me develop practical problem-solving skills and a better understanding of engineering trade-offs.

I particularly enjoyed the iterative layout process. I could experiment with different arrangements, evaluate the results, and gradually improve the design. Seeing the board take shape through these small decisions made PCB design especially interesting to me, and I look forward to turning the design into physical hardware.

Next, I will complete the remaining physical footprint checks from P3.02 and perform the comprehensive pre-manufacturing review in P3.04.

## Related Documentation

- [Main README](../../README.md)
- [Formal Schematic Design](../P3.01_Formal_Schematic/README.md)
- [Carrier PCB Pin Map](../P3.01_Formal_Schematic/pin_map.md)
- [Development Environment](../../docs/environment.md)
- [Project Specification & Roadmap](../../docs/project_plan.md)
- [Technical References](../../docs/references.md)
