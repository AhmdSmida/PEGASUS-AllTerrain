# PEGASUS All-Terrain Robot

4WD Bluetooth-controlled all-terrain robot built with an **ESP32-WROOM-32**, dual **BTS7960B** motor drivers, an **HC-05** Bluetooth module, four **JGB37-550 (12 V, 300 RPM)** geared DC motors, and **INJORA S5 Kraken Claw 1.9" (122 × 42 mm)** off-road tires.

---

## Repository Contents

```text
PEGASUS-AllTerrain/
├── README.md
├── BOM.md                                 # Complete parts list
├── mechanical/
│   └── cad/
│       ├── solidworks/                    # Custom 3D-printed PLA chassis + full assembly
│       │   ├── Pegasus Assembly.SLDASM
│       │   ├── Pegasus_Chassis_Bottom.SLDPRT
│       │   └── Pegasus_Chassis_Top.SLDPRT
│       └── cots/                          # Referenced drivetrain & battery CAD models
│           ├── JGB37-550_12V_300RPM.SLDPRT
│           ├── hex_coupling_6mm_30mm.SLDPRT
│           ├── injora_1p9_kraken_claw_wheel_122x42mm.SLDPRT
│           └── lipo_4s_6200mah_100c_purple.SLDPRT
└── firmware/
    ├── include/config.h                   # ESP32 GPIO pinout & drive parameters
    ├── lib/BTS7960/                       # BTS7960B H-bridge driver (Core 2.x & 3.x)
    │   ├── BTS7960Driver.h
    │   └── BTS7960Driver.cpp
    ├── src/main.cpp                       # Main Bluetooth 4WD controller
    └── protocol/bluetooth_protocol.md     # ASCII Bluetooth command table
```

---

## Hardware & Power

See [BOM.md](BOM.md) for full specifications and quantities.

- **Drivetrain Power:** 4S LiPo (`14.8 V` nom / `6200 mAh` / `100C`) wired directly to `B+` / `B-` on both **BTS7960B** drivers (2× **JGB37-550** motors wired in parallel per driver).
- **Logic Power:** 2× **18650** cells in series (`2S`, `7.4 V` nom) → **Switch** → **5 V buck converter** (≥ 2 A) powering **ESP32 `VIN`** and **HC-05 `VCC`**; both BTS7960B logic `VCC` pins powered from **ESP32 `3V3`** with common `GND`.

---

## ESP32-WROOM-32 Pinout

| Peripheral | Signal | ESP32 GPIO |
| --- | --- | :---: |
| **BTS7960B #1 (Left)** | `RPWM` / `LPWM` / `R_EN+L_EN` | `25` / `26` / `27` |
| **BTS7960B #2 (Right)** | `RPWM` / `LPWM` / `R_EN+L_EN` | `32` / `33` / `14` |
| **HC-05 Bluetooth** | `TXD` → `RX2` / `RXD` ← `TX2` | `16` / `17` (`9600` bps) |
| **Lights / Aux (`W`/`w`)** | Output / Onboard LED | `4` / `2` |

---

## Firmware & Control

Compile and flash `firmware/src/main.cpp` (with `firmware/include/config.h` and `firmware/lib/BTS7960/`) for **ESP32 Dev Module** (`ESP32-WROOM-32`) using Arduino IDE or PlatformIO. See [firmware/protocol/bluetooth_protocol.md](firmware/protocol/bluetooth_protocol.md) for all Bluetooth commands (`F`, `B`, `L`, `R`, `G`, `I`, `H`, `J`, `S`, `0–9`, `q`, `W`, `w`).
