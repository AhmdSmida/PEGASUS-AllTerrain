#pragma once

#include <Arduino.h>

// ============================================================================
// PEGASUS All-Terrain — Hardware Pinout & Tuning Configuration (ESP32-WROOM-32)
// Matches: electrical/wiring/wiring_diagram.md
// ============================================================================

// --- HC-05 Bluetooth Module (Hardware UART2) ---
constexpr int PIN_BT_RX = 16;          // ESP32 RX2 <- HC-05 TXD
constexpr int PIN_BT_TX = 17;          // ESP32 TX2 -> HC-05 RXD
constexpr uint32_t BT_BAUD_RATE = 9600;
constexpr uint32_t USB_DEBUG_BAUD = 115200;

// --- BTS7960B #1: Left Drive Channel (FL + RL JGB37-550 in parallel) ---
constexpr int PIN_LEFT_RPWM = 25;
constexpr int PIN_LEFT_LPWM = 26;
constexpr int PIN_LEFT_EN   = 27;      // Connected to both R_EN & L_EN

// --- BTS7960B #2: Right Drive Channel (FR + RR JGB37-550 in parallel) ---
constexpr int PIN_RIGHT_RPWM = 32;
constexpr int PIN_RIGHT_LPWM = 33;
constexpr int PIN_RIGHT_EN   = 14;     // Connected to both R_EN & L_EN

// --- Lights / Aux Output (W = ON, w = OFF) & Status LED ---
constexpr int PIN_LIGHTS     = 4;      // Drives external N-MOSFET / transistor gate
constexpr int PIN_STATUS_LED = 2;      // Onboard ESP32 DevKit blue LED

// --- Motor Polarity Inversion (flip true/false if a side spins backward on 'F') ---
constexpr bool INVERT_LEFT_SIDE  = false;
constexpr bool INVERT_RIGHT_SIDE = false;

// --- LEDC PWM Settings (20 kHz ultrasonic = silent motors, 8-bit 0..255) ---
constexpr uint32_t PWM_FREQ_HZ        = 20000;
constexpr uint8_t  PWM_RESOLUTION_BIT = 8;

// LEDC channels (used on Arduino-ESP32 Core 2.x; Core 3.x auto-assigns per pin)
constexpr uint8_t LEDC_CH_LEFT_RPWM  = 0;
constexpr uint8_t LEDC_CH_LEFT_LPWM  = 1;
constexpr uint8_t LEDC_CH_RIGHT_RPWM = 2;
constexpr uint8_t LEDC_CH_RIGHT_LPWM = 3;

// ============================================================================
// Drive Dynamics & Tuning (Full 0..255 PWM Range)
// ============================================================================

// Diagonal turn bias (used for G, I, H, J): inner wheel runs at 45% of outer wheel.
constexpr float DIAGONAL_TURN_BIAS = 0.45f;

// Pivot turn speed scaling (L / R): 85% of active speed for controlled skid-steer.
constexpr float PIVOT_TURN_SCALE = 0.85f;

// Smooth acceleration / deceleration slew rate (PWM counts per 10 ms control tick).
// Set to 255 to disable ramping for instant step response.
constexpr int16_t RAMP_STEP_PER_TICK = 18;
constexpr uint32_t CONTROL_LOOP_MS   = 10;

// ============================================================================
// Safety Watchdog (Failsafe Stop on Lost Bluetooth Signal)
// ============================================================================
// Many Bluetooth RC apps transmit commands continuously (~50–100 ms) while a
// button is held and send 'S' on release. Set ENABLE_CMD_TIMEOUT = false if
// your controller app sends only a single character once on press without repeat.
constexpr bool     ENABLE_CMD_TIMEOUT = true;
constexpr uint32_t CMD_TIMEOUT_MS     = 600;
