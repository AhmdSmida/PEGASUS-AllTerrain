#include <Arduino.h>
#include <math.h>
#include "config.h"
#include "BTS7960Driver.h"

// ============================================================================
// PEGASUS All-Terrain — ESP32-WROOM-32 Bluetooth 4WD Controller
// Hardware: ESP32-WROOM-32 + 2x BTS7960B + HC-05 (UART2) + 4x JGB37-550
// ============================================================================

static BTS7960Driver leftDrive(
    PIN_LEFT_RPWM, PIN_LEFT_LPWM, PIN_LEFT_EN,
    LEDC_CH_LEFT_RPWM, LEDC_CH_LEFT_LPWM,
    INVERT_LEFT_SIDE
);

static BTS7960Driver rightDrive(
    PIN_RIGHT_RPWM, PIN_RIGHT_LPWM, PIN_RIGHT_EN,
    LEDC_CH_RIGHT_RPWM, LEDC_CH_RIGHT_LPWM,
    INVERT_RIGHT_SIDE
);

// Speed presets (0..255) mapped to commands '0'..'9' and 'q' (full uncapped PWM).
static constexpr uint8_t SPEED_TABLE[11] = {
    0,    // '0' -> 0%   (stopped)
    150,  // '1' -> ~59%
    162,  // '2' -> ~64%
    174,  // '3' -> ~68%
    185,  // '4' -> ~73%
    197,  // '5' -> ~77%
    208,  // '6' -> ~82%
    220,  // '7' -> ~86%
    232,  // '8' -> ~91%
    244,  // '9' -> ~96%
    255   // 'q' -> 100% (max speed)
};

static uint8_t  g_speedPwm         = SPEED_TABLE[6]; // Default ~82% preset
static char     g_activeMotionCmd  = 'S';
static bool     g_lightsOn         = false;
static uint32_t g_lastMotionRxMs   = 0;
static uint32_t g_lastControlMs    = 0;
static bool     g_timeoutTripped   = false;

static void applyMotionCommand(char cmd) {
    const int16_t spd      = static_cast<int16_t>(g_speedPwm);
    const int16_t diagSpd  = static_cast<int16_t>(roundf(spd * DIAGONAL_TURN_BIAS));
    const int16_t pivotSpd = static_cast<int16_t>(roundf(spd * PIVOT_TURN_SCALE));

    int16_t leftTarget  = 0;
    int16_t rightTarget = 0;

    switch (cmd) {
        case 'F':  // Forward
            leftTarget  =  spd;
            rightTarget =  spd;
            break;

        case 'B':  // Backward / Reverse
            leftTarget  = -spd;
            rightTarget = -spd;
            break;

        case 'L':  // Differential / pivot turn left
            leftTarget  = -pivotSpd;
            rightTarget =  pivotSpd;
            break;

        case 'R':  // Differential / pivot turn right
            leftTarget  =  pivotSpd;
            rightTarget = -pivotSpd;
            break;

        case 'G':  // Forward-Left (left PWM lower than right)
            leftTarget  =  diagSpd;
            rightTarget =  spd;
            break;

        case 'I':  // Forward-Right (right PWM lower than left)
            leftTarget  =  spd;
            rightTarget =  diagSpd;
            break;

        case 'H':  // Back-Left (reverse with left bias)
            leftTarget  = -diagSpd;
            rightTarget = -spd;
            break;

        case 'J':  // Back-Right (reverse with right bias)
            leftTarget  = -spd;
            rightTarget = -diagSpd;
            break;

        case 'S':  // Stop
        default:
            leftTarget  = 0;
            rightTarget = 0;
            break;
    }

    leftDrive.setTarget(leftTarget);
    rightDrive.setTarget(rightTarget);
}

static void setLights(bool on) {
    g_lightsOn = on;
    digitalWrite(PIN_LIGHTS, g_lightsOn ? HIGH : LOW);
    digitalWrite(PIN_STATUS_LED, g_lightsOn ? HIGH : LOW);
}

static void handleCommandChar(char c) {
    // Ignore whitespace / line endings sent by serial monitors
    if (c == '\r' || c == '\n' || c == ' ' || c == '\t') {
        return;
    }

    switch (c) {
        // Motion commands
        case 'F':
        case 'B':
        case 'L':
        case 'R':
        case 'G':
        case 'I':
        case 'H':
        case 'J':
            g_activeMotionCmd = c;
            g_lastMotionRxMs  = millis();
            g_timeoutTripped  = false;
            applyMotionCommand(g_activeMotionCmd);
            break;

        case 'S':
        case 'D':  // Some Bluetooth RC apps send 'D' for "Stop All"
            g_activeMotionCmd = 'S';
            g_lastMotionRxMs  = millis();
            g_timeoutTripped  = false;
            leftDrive.stopImmediate();
            rightDrive.stopImmediate();
            break;

        // Speed presets: '0'..'9' and 'q'
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9': {
            uint8_t idx = static_cast<uint8_t>(c - '0');
            g_speedPwm = SPEED_TABLE[idx];
            if (g_activeMotionCmd != 'S') {
                applyMotionCommand(g_activeMotionCmd);
            }
            Serial.printf("[PEGASUS] Speed preset '%c' -> PWM=%u/255\n", c, g_speedPwm);
            break;
        }

        case 'q':
            g_speedPwm = SPEED_TABLE[10];
            if (g_activeMotionCmd != 'S') {
                applyMotionCommand(g_activeMotionCmd);
            }
            Serial.printf("[PEGASUS] Speed preset 'q' (MAX) -> PWM=%u/255\n", g_speedPwm);
            break;

        // Front Lights / Aux toggle
        case 'W':
            setLights(true);
            Serial.println("[PEGASUS] Lights ON");
            break;

        case 'w':
            setLights(false);
            Serial.println("[PEGASUS] Lights OFF");
            break;

        default:
            // Ignore unknown characters safely
            break;
    }
}

void setup() {
    Serial.begin(USB_DEBUG_BAUD);
    Serial2.begin(BT_BAUD_RATE, SERIAL_8N1, PIN_BT_RX, PIN_BT_TX);

    pinMode(PIN_LIGHTS, OUTPUT);
    pinMode(PIN_STATUS_LED, OUTPUT);
    setLights(false);

    // Initialize both BTS7960B drivers safely at 0 PWM before enabling
    leftDrive.begin(PWM_FREQ_HZ, PWM_RESOLUTION_BIT);
    rightDrive.begin(PWM_FREQ_HZ, PWM_RESOLUTION_BIT);
    leftDrive.setEnabled(true);
    rightDrive.setEnabled(true);

    g_lastMotionRxMs = millis();
    g_lastControlMs  = millis();

    Serial.println();
    Serial.println("================================================");
    Serial.println(" PEGASUS All-Terrain — ESP32-WROOM-32 Ready");
    Serial.printf(" HC-05 UART2: RX=GPIO%d, TX=GPIO%d @ %lu bps\n",
                  PIN_BT_RX, PIN_BT_TX, static_cast<unsigned long>(BT_BAUD_RATE));
    Serial.println(" PWM Range: 0..255 (uncapped, 20 kHz)");
    Serial.println("================================================");
}

void loop() {
    // 1. Read incoming Bluetooth SPP commands from HC-05 (UART2)
    while (Serial2.available() > 0) {
        handleCommandChar(static_cast<char>(Serial2.read()));
    }

    // 2. Also accept commands from USB Serial Monitor for bench testing
    while (Serial.available() > 0) {
        handleCommandChar(static_cast<char>(Serial.read()));
    }

    const uint32_t now = millis();

    // 3. Safety watchdog: stop if active motion command goes stale
    if (ENABLE_CMD_TIMEOUT && g_activeMotionCmd != 'S') {
        if ((now - g_lastMotionRxMs) > CMD_TIMEOUT_MS) {
            g_activeMotionCmd = 'S';
            leftDrive.setTarget(0);
            rightDrive.setTarget(0);
            if (!g_timeoutTripped) {
                g_timeoutTripped = true;
                Serial.println("[PEGASUS] Watchdog timeout -> STOP");
            }
        }
    }

    // 4. Fixed-rate motor control / slew-rate ramp update (100 Hz)
    if ((now - g_lastControlMs) >= CONTROL_LOOP_MS) {
        g_lastControlMs = now;
        leftDrive.update(RAMP_STEP_PER_TICK);
        rightDrive.update(RAMP_STEP_PER_TICK);
    }
}
