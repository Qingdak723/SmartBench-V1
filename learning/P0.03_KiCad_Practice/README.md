# P0.03 — KiCad PCB Design Practice

## Overview

This practice project is part of the SmartBench-V1
development process. Its purpose is to learn the
complete PCB design workflow in KiCad before
designing the SmartBench hardware.

A simple 5V LED circuit was designed as a
two-layer through-hole PCB.

## Circuit Design

| Reference | Component | Value |
|---|---|---|
| J1 | 2-pin power connector | 5V / GND |
| R1 | Resistor | 330 Ω |
| D1 | LED | Red |

### Schematic

![Schematic](images/schematic.png)

## PCB Design

- Two-layer PCB
- Through-hole components (THT)
- Front copper routing (F.Cu)
- Back copper ground plane (B.Cu)
- Thermal relief connections
- 45-degree trace routing
- Board outline and component silkscreen

### PCB Layout

![PCB Layout](images/pcb_layout.png)

## 3D Visualization

### Front View

![Front View](images/pcb_3d_front.png)

### Back View

![Back View](images/pcb_3d_back.png)

## Design Verification

| Check | Result |
|---|---|
| Electrical Rules Check (ERC) | Passed |
| Design Rules Check (DRC) | Passed |
| DRC Errors | 0 |
| DRC Warnings | 0 |
| Unconnected Items | 0 |
| Schematic-PCB Consistency | Passed |
| Gerber Layer Inspection | Passed |
| Drill Alignment Inspection | Passed |

![DRC Result](images/drc_result.png)

## Manufacturing Files

The `gerbers/` directory contains:

- Front and back copper layers
- Front and back solder mask layers
- Front and back silkscreen layers
- Board outline
- Gerber job file
- PTH and NPTH drill files

The exported files were visually inspected
using KiCad Gerber Viewer.

## Learning Outcomes

- Schematic capture and electrical verification
- Symbol and footprint assignment
- PCB component placement
- Copper trace routing
- Ground plane design
- Copper clearance and thermal relief
- PCB layer identification
- Design rule verification
- Gerber and drill file generation
- Manufacturing file inspection

## Project Status

Digital PCB design and file verification completed.

Physical fabrication, soldering, and electrical
testing have not been performed.