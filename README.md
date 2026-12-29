# PEGASUS All-Terrain Robot

An open-source, 4WD Bluetooth-controlled all-terrain robotic platform powered by an **ESP32-WROOM-32**, dual **BTS7960B** high-current H-bridge motor drivers, and four **JGB37-550 (12V, 300 RPM)** geared DC motors riding on **INJORA 1.9" (122 × 42 mm)** off-road tires.

Repository: [github.com/AhmdSmida/PEGASUS-AllTerrain](https://github.com/AhmdSmida/PEGASUS-AllTerrain)

---

## Repository Structure

The project is organized into three main engineering domains:

```text
PEGASUS-AllTerrain/
├── README.md                  # Project overview and roadmap
├── BOM.md                     # Detailed Bill of Materials (mechanical, electrical, power)
├── .gitignore                 # SolidWorks, EDA, firmware build, and OS ignores
├── .gitattributes             # Binary handling for CAD & media assets
│
├── mechanical/                # 3D CAD and manufacturing exports
│   ├── cad/
│   │   ├── solidworks/        # Native SolidWorks chassis parts & full 15-part assembly
│   │   ├── step/              # Neutral STEP (.step) exports for cross-CAD sharing
│   │   └── cots/              # Off-the-shelf 3D models (motors, couplings, wheels, 4S LiPo)
│   └── manufacturing/
│       ├── stl/               # 3D-printable meshes (.stl / .3mf)
│       ├── dxf/               # 2D laser/CNC cut profiles (.dxf)
│       └── drawings/          # 2D engineering drawings (.pdf / .SLDDRW)
│
└── firmware/                  # ESP32-WROOM-32 source code and Bluetooth protocol
    ├── platformio.ini         # PlatformIO project config (esp32dev)
    ├── src/                   # Main application source files
    ├── include/               # Header files, pin definitions, tuning parameters
    ├── lib/                   # Reusable BTS7960 motor driver library
    └── protocol/              # Bluetooth command protocol specification
```

---

## Hardware Summary

For full specifications, quantities, and product links, see [BOM.md](BOM.md).

| Subsystem | Component | Qty | Notes |
| --- | --- | :---: | --- |
| **Compute** | ESP32-WROOM-32 | 1 | Main microcontroller |
| **Motor Control** | BTS7960B (IBT-2) Motor Driver | 2 | High-current H-bridge drivers (left/right drive channels) |
| **Communication** | HC-05 Bluetooth Module | 1 | Classic Bluetooth SPP serial telemetry & drive control |
| **Drivetrain Power** | PURPLE 4S LiPo — 14.8V 6200mAh 100C (91.76Wh) | 1 | Hardcase pack for motor power bus |
| **Logic Power** | 2× 18650 Li-ion (2S, 7.4V) → SPST Switch → 5V Buck (≥2A) | 1 set | Regulated `5.0 V` rail for ESP32 `VIN` & HC-05 `VCC` |
| **Actuators** | JGB37-550 Geared DC Motor (12V, 300 RPM) | 4 | 4WD skid-steer drivetrain |
| **Shaft Coupling** | Hex Wheel Coupling (6 mm shaft bore, 30 mm length) | 4 | Couples motor shafts to wheel hubs |
| **Wheels & Tires** | INJORA S5 Kraken Claw 1.9" M/T Tires (122 × 42 mm) + 1.9" Wheels | 4 | Off-road crawler tires & CNC beadlock rims (`.SLDPRT` + `.STEP` modeled) |

---

## Documentation Index

- **[Bill of Materials](BOM.md)** — Complete mechanical, electrical, and power component list.
- **[Bluetooth Command Protocol](firmware/protocol/bluetooth_protocol.md)** — HC-05 UART2 ASCII command reference (`F`, `B`, `L`, `R`, `G`, `I`, `H`, `J`, `S`, `0–9`, `q`, `W`/`w`).

---

## Project Status & Roadmap

- [x] Organize repository structure (`mechanical/`, `firmware/`)
- [x] Upload SolidWorks chassis parts (`Pegasus_Chassis_Bottom.SLDPRT`, `Pegasus_Chassis_Top.SLDPRT`)
- [x] Model JGB37-550 motors, 6 mm × 30 mm hex couplings, 1.9" INJORA Kraken Claw wheels, and PURPLE 4S LiPo into `mechanical/cad/cots/`
- [x] Assemble complete 15-part 4WD robot (`Pegasus Assembly.SLDASM`) and export neutral `.STEP` files into `mechanical/cad/step/`
- [x] Build and compile-verify ESP32-WROOM-32 firmware (`BTS7960Driver` + `main.cpp`) and HC-05 Bluetooth command protocol
- [ ] Export manufacturing files (`.DXF` / `.STL` / 2D drawings)
