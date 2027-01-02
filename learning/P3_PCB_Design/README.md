# P3 — PCB Design & Fabrication Preparation

*From a verified breadboard prototype to a fabrication-ready two-layer carrier PCB.*

![Status](https://img.shields.io/badge/Status-Order_Submitted-2F81F7?style=flat-square)
![Software](https://img.shields.io/badge/Software-KiCad_10.0-475569?style=flat-square)
![Hardware](https://img.shields.io/badge/Hardware-2_Layer_PCB-475569?style=flat-square)

**Development:** December 29, 2026 – January 2, 2027

I designed a carrier PCB for SmartBench V1 using the electrical interfaces established in [P2.05](../P2.05_Prototype_Acceptance/README.md). I completed the schematic, layout, physical component measurements, footprint revisions, design checks, and fabrication-file preparation. On January 2, I submitted an order for five boards to JLCPCB.

> [!NOTE]
> The final design passed the enabled digital checks, and the exported manufacturing files were visually reviewed. The order has been submitted; production approval, board receipt, physical assembly, and electrical validation are pending.

## Development Objective

My previous PCB design experience was limited to the simple LED circuit I completed during [P0.03](../P0.03_KiCad_Practice/README.md). SmartBench gave me my first opportunity to independently design a complete PCB for my own hardware project. I wanted to become familiar with the full development workflow, including electrical protection, component footprints, routing, and manufacturing requirements.

## Project Files

| File | Description |
| :--- | :--- |
| [KiCad project](../../hardware/SmartBench_V1/SmartBench_V1.kicad_pro) | Open in KiCad 10.0; includes project design rules |
| [Schematic](../../hardware/SmartBench_V1/SmartBench_V1.kicad_sch) | Circuit and module interfaces |
| [PCB layout](../../hardware/SmartBench_V1/SmartBench_V1.kicad_pcb) | Final REV 1.0 board |
| [Project footprint library](../../hardware/SmartBench_V1/SmartBench.pretty/) | Revised fuseholder and terminal footprints |
| [Footprint library table](../../hardware/SmartBench_V1/fp-lib-table) | Project-relative library configuration |
| [Carrier PCB pin map](pin_map.md) | Verified logical connections and test-point assignments |
| [Manufacturing ZIP](../../manufacturing/SmartBench_V1_REV1.0_Gerber.zip) | Nine Gerber and Excellon files used for the order |

See the [Development Environment](../../docs/environment.md) for software versions and dependencies.

## Development Process

### P3.01 — Formal Schematic Design

I retained the verified 3.3 V I2C bus (GPIO4/GPIO5), shared ground, and independent load supply from P2.05. I selected screw terminals to simplify connections to the external supply, load, and INA219 measurement terminals.

| Design feature | Purpose |
| :--- | :--- |
| J1 / J2 | Four-pin INA219 / OLED interfaces; checked against actual module pin labels |
| F1 | Series input fuse, 500 mA design rating |
| R1 / R2 | Optional 4.7 kΩ I2C pull-ups, DNP by default |
| C1 / C2 | 100 nF supply decoupling near OLED / INA219 in the routed layout |
| TP1–TP7 | Access to the seven functional nets for measurement and troubleshooting |

![Carrier schematic](figures/SmartBench_V1.svg)

<sub>*Schematic exported on December 29, 2026; electrical connectivity was retained through the footprint revisions.*</sub>

I added a ground PWR_FLAG and resolved disconnected wire-end warnings during the schematic review. The seven functional nets were cross-checked against the [exported netlist](validation/netlist.xml).

> [!WARNING]
> Operate SmartBench only within the 1–5 V DC design envelope, with the independent load supply limited to no more than 250 mA. The 500 mA fuse is supplementary protection; it does not enforce the 250 mA operating limit. Keep the positive supply rails separate and share ground.

### P3.02 — Footprint & Mechanical Design

I selected initial footprints using the available component specifications. After the components arrived, I used calipers to measure the fuseholder and terminals, and checked the header mating fit.

| Component | Measured dimension |
| :--- | :--- |
| F1 fuseholder with cover | 26.85 × 9.16 mm overall footprint envelope |
| F1 pin outside-to-outside span | 23.21 mm; rectangular pin cross-section 1.34 × 0.38 mm |
| F1 derived pin-center pitch | Approximately 22.83 mm (23.21 − 0.38 mm) |
| Three-position terminal | 15.07 × 10.34 mm body; outer pin span 10.98 mm |
| Terminal pins | 0.93 × 0.78 mm cross-section |
| Header solder pins | 0.64 × 0.34 mm cross-section |

[Fuseholder with cover](figures/fuseholder_assembled.heic) · [Fuseholder with cover removed](figures/fuseholder_disassembled.heic)

The terminal pitch was estimated at approximately 5.03 mm from the measured span and pin width. I retained the standard 5.08 mm footprint pitch. The measurements are pre-assembly observations; actual insertion into the manufactured board remains unverified.

| Parameter | Initial design | Final design |
| :--- | ---: | ---: |
| F1 pin pitch | 22.60 mm | 22.80 mm |
| F1 drill | Initial footprint | 1.80 mm |
| J3 / J4 / J5 drill | 1.30 mm | 1.50 mm |
| Terminal pitch | 5.08 mm | 5.08 mm |

I saved the revised footprints in the project library, synchronized the PCB and schematic assignments, and registered a project-relative terminal library alias to satisfy the terminal symbol's footprint filter. The final library retains the original fuseholder filename for compatibility; its actual pad pitch is 22.80 mm.

C1 and C2 are specified as 100 nF, 50 V radial ceramic capacitors. The selected listing specifies 2.54 mm lead spacing and 0.30 mm lead diameter, compatible in nominal dimensions with the existing 2.50 mm pitch and 0.80 mm PCB drill. Purchase and actual fit remain pending.

### P3.03 — Dual-Layer PCB Layout

I iterated on the placement of the MCU, module interfaces, load terminals, and test points. I routed the main positive load path first, then the logic supply and I2C signals. Limited routing space led me to route most of SDA on B.Cu and retain its test-point connection on F.Cu.

| Layout parameter | Design value |
| :--- | ---: |
| Board outline | 95 × 85 mm |
| Copper layers | 2 |
| Default signal / power / load trace width | 0.25 / 0.50 / 0.80 mm |
| Net-class clearance | 0.20 mm |
| Via diameter / drill | 0.80 / 0.40 mm |
| Mounting holes | 4 × 3.20 mm |
| Ground plane | B.Cu |

![Component placement and routing](figures/component_placement.webp)

![Ground copper zone](figures/ground_plane.webp)

<sub>*December 30 intermediate placement and ground-plane views.*</sub>

I added silk labels for the project revision, connectors, polarity, and test-point nets, and checked the terminal opening orientation in the 3D viewer.

![Front view of the PCB](figures/pcb_front.webp)

![Back view of the PCB](figures/pcb_back.webp)

<sub>*December 30 digital layout previews, before the final January 2 footprint refinements. Some module and custom component 3D models are absent.*</sub>

### P3.04 — Design Verification

I reviewed the electrical connectivity, mechanical dimensions, manufacturing constraints, and library assignments. After the footprint revisions, I repeated ERC and DRC and resolved the library-copy and footprint-filter issues.

| Check | Result |
| :--- | ---: |
| January 2 ERC errors / warnings | 0 / 0 |
| January 2 DRC errors / warnings | 0 / 0 |
| Unconnected items | 0 |
| Schematic parity issues (GUI) | 0 |
| Functional nets cross-checked | 7/7 |

Final reports: [ERC](validation/final_erc.rpt) · [DRC](validation/final_drc.rpt).

<sub>*The enabled checks passed. Four ERC checks and one DRC tuning-profile check remain ignored; the reports list their scope. The December 29 [ERC](validation/erc_report.txt) and December 30 [DRC](validation/drc_report.txt) are retained as historical snapshots.*</sub>

### P3.05 — Fabrication Preparation

I exported the final Gerber and separate plated/non-plated Excellon drill files, inspected the manufacturing layers in the viewer, and reviewed JLCPCB's board preview. I submitted the order on January 2, 2027.

| Manufacturing parameter | Order configuration |
| :--- | :--- |
| Material | FR-4, TG135 |
| Board thickness | 1.6 mm |
| Outer copper | 1 oz |
| Solder mask / silkscreen | Green / white |
| Surface finish | Lead-free OSP |
| Minimum drill process option | 0.30 mm |
| Quantity | 5 boards |
| Inspection | AOI and flying-probe testing |
| Assembly | Manual soldering; no SMT service or stencil |

The [manufacturing ZIP](../../manufacturing/SmartBench_V1_REV1.0_Gerber.zip) contains seven Gerber layers and two drill files. The order requires production artwork confirmation. No fabricated boards or assembled-board test results are available at this stage.

## Reflection & Next Steps

This was my first time independently designing a complete PCB for a personal hardware project. During schematic design, I explored circuit protection, pull-up resistors, decoupling capacitors, and test points. I became particularly interested in how to anticipate potential circuit problems and select appropriate protection methods in future designs.

During layout, I learned how component placement can simplify routing and how to use both copper layers when routing space is limited. I enjoyed working through these constraints and gradually improving the board.

Physical measurements, footprint modifications, and production-file preparation were also new to me. Completing the full workflow helped me become much more familiar with KiCad, and I expect this experience to be valuable when I design PCBs in future projects.

Next, I will review the production artwork, assemble the manufactured board, and verify its electrical operation.

## Related Documentation

- [Main README](../../README.md)
- [Development Environment](../../docs/environment.md)
- [Project Specification & Roadmap](../../docs/project_plan.md)
- [Technical References](../../docs/references.md)
- [P2.05 Prototype Pin Map](../P2.05_Prototype_Acceptance/pin_map.md)
