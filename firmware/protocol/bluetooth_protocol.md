# PEGASUS All-Terrain — Bluetooth SPP Command Protocol

Communication runs over Classic Bluetooth Serial Port Profile (SPP) through the **HC-05** module wired to ESP32 hardware **UART2** (`RX2 = GPIO 16`, `TX2 = GPIO 17`).

## Serial Link Parameters

| Parameter | Default Value |
| --- | --- |
| **Baud Rate** | `9600 bps` (HC-05 factory data-mode default; configurable in `firmware/include/config.h`) |
| **Framing** | `8N1` (8 data bits, no parity, 1 stop bit) |
| **Encoding** | Single-byte ASCII characters (no line terminator required; `\r` / `\n` ignored) |
| **Compatible Apps** | Standard Android "Bluetooth RC Controller" / "Arduino Bluetooth Control" apps |

---

## Command Reference Table

### 1. Motion Commands

| Command | Meaning | Left Drive (BTS7960B #1) | Right Drive (BTS7960B #2) |
| :---: | --- | :---: | :---: |
| `F` | **Forward** | `+speed` | `+speed` |
| `B` | **Backward / Reverse** | `-speed` | `-speed` |
| `L` | **Left (Pivot Turn)** | `-0.85 × speed` | `+0.85 × speed` |
| `R` | **Right (Pivot Turn)** | `+0.85 × speed` | `-0.85 × speed` |
| `G` | **Forward-Left** | `+0.45 × speed` | `+speed` |
| `I` | **Forward-Right** | `+speed` | `+0.45 × speed` |
| `H` | **Back-Left** | `-0.45 × speed` | `-speed` |
| `J` | **Back-Right** | `-speed` | `-0.45 × speed` |
| `S` | **Stop** | `0` (immediate stop) | `0` (immediate stop) |

*(Note: `D` is also accepted as an alias for `S` for apps that emit `D` on "Stop All".)*

### 2. Speed Presets (`0`–`9`, `q`)

Each preset maps directly to an 8-bit PWM duty cycle (`0`–`255`, uncapped):

| Command | PWM Duty (`0–255`) | Duty Cycle % |
| :---: | :---: | :---: |
| `0` | `0` | `0%` |
| `1` | `150` | `59%` |
| `2` | `162` | `64%` |
| `3` | `174` | `68%` |
| `4` | `185` | `73%` |
| `5` | `197` | `77%` |
| `6` *(default)* | `208` | `82%` |
| `7` | `220` | `86%` |
| `8` | `232` | `91%` |
| `9` | `244` | `96%` |
| `q` *(max)* | `255` | `100%` |

### 3. Auxiliary / Lights Commands

| Command | Meaning | Hardware Action |
| :---: | --- | --- |
| `W` | **Lights / Aux ON** | Sets `GPIO 4` (`PIN_LIGHTS`) and onboard `GPIO 2` (`PIN_STATUS_LED`) `HIGH` |
| `w` | **Lights / Aux OFF** | Sets `GPIO 4` (`PIN_LIGHTS`) and onboard `GPIO 2` (`PIN_STATUS_LED`) `LOW` |

---

## Watchdog Behavior (Continuous vs. Single-Shot Apps)

- By default (`ENABLE_CMD_TIMEOUT = true`, `CMD_TIMEOUT_MS = 600` in `firmware/include/config.h`), if the robot is moving and receives no motion byte for `600 ms` (e.g., Bluetooth disconnect or out-of-range), it ramps smoothly to **Stop**.
- If your Bluetooth controller app sends only **one** character on press (without repeating while held) and `S` on release, set `ENABLE_CMD_TIMEOUT = false` in `firmware/include/config.h`.
