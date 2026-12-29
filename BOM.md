# Bill of Materials (BOM) — PEGASUS All-Terrain

Complete list of mechanical, electrical, and power components used in the PEGASUS All-Terrain robot.

## 1. Electronics & Control

| # | Component | Specification | Qty | Role |
| :-: | --- | --- | :-: | --- |
| 1 | **ESP32-WROOM-32** | Dual-core 240 MHz MCU, Wi-Fi/BT, 3.3V logic | 1 | Main controller |
| 2 | **BTS7960B** | 43A dual half-bridge / H-bridge motor driver, 5.5V–27V motor supply | 2 | Left & right motor channels (2 motors per driver) |
| 3 | **HC-05** | Classic Bluetooth 2.0+EDR SPP serial module (UART) | 1 | Wireless drive control link |

## 2. Power System

| # | Component | Specification | Qty | Role |
| :-: | --- | --- | :-: | --- |
| 4 | **PURPLE 4S LiPo Hardcase** | 4S (14.8V nominal, 16.8V max), 6200 mAh, 100C, 91.76 Wh | 1 | High-current motor power bus |
| 5 | **18650 Li-ion Batteries** | 3.7V nominal rechargeable Li-ion cells (wired 2S = 7.4V nom / 8.4V max) | 2 | Logic / control electronics power pack |
| 6 | **Switch** | ≥ 3A DC inline power switch | 1 | Logic rail ON/OFF (between 2S 18650 & 5V buck) |
| 7 | **5V Buck Converter** | MP1584EN / LM2596 step-down regulator (set to 5.00V, ≥ 2A) | 1 | Regulates 2S 18650 to clean 5.0V for ESP32 & HC-05 |

## 3. Drivetrain & Mechanical Hardware

| # | Component | Specification | Qty | Role |
| :-: | --- | --- | :-: | --- |
| 8 | **JGB37-550 DC Gearmotor** | 12V, 300 RPM, 37 mm gearbox OD, 6 mm D-shaft | 4 | 4WD propulsion |
| 9 | **Hex Wheel Coupling** | 6 mm motor shaft bore, 30 mm coupling length, RC hex drive | 4 | Shaft-to-wheel adapter |
| 10 | **INJORA S5 Kraken Claw 1.9" Tires** | 4.75" OD (122 mm × 42 mm), S5 compound M/T | 4 | All-terrain tires |
| 11 | **1.9" RC Beadlock Wheels / Rims** | 1.9" beadlock rims with 12 mm hex pocket | 4 | Wheel hubs |

## 4. Custom Structural Parts

| Part File | Location | Description | Manufacturing Process |
| --- | --- | --- | --- |
| `Pegasus_Chassis_Bottom.SLDPRT` | `mechanical/cad/solidworks/` | Lower chassis plate / body | FDM 3D Printed (PLA) |
| `Pegasus_Chassis_Top.SLDPRT` | `mechanical/cad/solidworks/` | Upper chassis cover / deck | FDM 3D Printed (PLA) |
