# MicroMouse (M.M I – M.M X) — Autonomous Maze-Solving Robot

**Personal Hardware, PCB & Robotics Project — 10 Progressive Iterations (2024–2026)**

Designed, fabricated, SMD-soldered, and iteratively evolved an autonomous maze-solving micromouse from an initial breadboard/ultrasonic prototype through **10 full mechanical and electrical revisions** (`M.M III` exhibited at the Haifa Robotics Competition; `M.M X` featuring a custom stacked dual-PCB architecture).

![MicroMouse M.M X Assembled Hardware](docs/images/mmx_assembled_hardware.jpg)

---

## Engineering Architecture

### 1. Custom Stacked Dual-PCB Design (`hardware/kicad_mmx/` & `hardware/altium_early_rev/`)
- **M.M X Dual-Board Stack (KiCad):** Vertically stacked `MicromouseXTop` and `MicromouseXBottom` PCBs linked via board-to-board headers and mechanical spacers to minimize footprint while keeping sensing, power, and compute cleanly separated (full schematics, layouts, and 2/4-layer Gerbers included).
- **Early PCB Revision (Altium Designer):** Included in `hardware/altium_early_rev/` (`micrmouse.PrjPcb`, `PCB3.PcbDoc`, `Sheet3.SchDoc`).
- **Core Electronics (M.M X):**
  - **MCU:** Raspberry Pi Pico W (**RP2040**)
  - **Motor Driver & Actuation:** MX1508 dual H-bridge driving 250 RPM DC gear motors with built-in quadrature encoders
  - **IMU:** MPU-6050 6-axis gyro/accelerometer over I2C (`SDA: GP14`, `SCL: GP15`)
  - **Wall Sensing:** 3 directional IR emitter/receiver pairs (`0°` front and `±45°` diagonal) with 3D-printed optical isolation baffles to eliminate sensor cross-talk
  - **Status Telemetry:** Onboard RGB LED (`R: GP20`, `G: GP21`, `B: GP19`)

### 2. Mechanical CAD Evolution (`mechanical/`)
Progressive weight and footprint reduction across `SolidWorks` (`M.M IV`, `M.M V`, `M.M VI`, plus full competition `maze/` assembly) and `Onshape` (`M.M X` modular enclosed chassis and custom printed wheels):

| M.M X — Onshape CAD Assembly | M.M V — SolidWorks Stacked Dual-PCB Cutaway |
|---|---|
| ![M.M X CAD](docs/images/mmx_onshape_cad.png) | ![M.M V Stacked PCB CAD](docs/images/mmv_stacked_pcb_cad.png) |

### 3. Embedded C++ Verification & Control Firmware (`firmware/`)
- Closed-loop motor & quadrature encoder telemetry (`motor_control.ino`, `encoder_telemetry.ino`, `encoder_stop_test.ino`)
- MPU-6050 I2C gyro heading tracking & 90° turn calibration (`mpu6050_gyro.ino`, `turn_calibration.ino`)
- IR emitter/receiver wall-distance calibration (`ir_sensor_test.ino`)
- Maze navigation architecture designed around **Modified Flood Fill** exploration, **A\*** fast-run path planning, and 1-byte-per-cell bitwise wall representation for standard 16×16 competition mazes.

---

## Repository Structure
```text
MicroMouse/
├── hardware/
│   ├── kicad_mmx/             # M.M X stacked dual-PCB (top_board & bottom_board KiCad + Gerbers)
│   └── altium_early_rev/      # Earlier Altium Designer schematic, PCB, libraries & DXF outline
├── mechanical/
│   ├── MM_X/                  # M.M X chassis & wheel CAD parts
│   ├── MM_6/ MM_5/ MM_4/      # Earlier SolidWorks assemblies, parts & STLs
│   └── maze/                  # Competition maze wall/pole/plate SolidWorks assembly
├── firmware/                  # RP2040 / Arduino C++ verification & control firmware
└── docs/images/               # Assembled hardware photos & CAD evolution renders
```
