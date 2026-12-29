#pragma once

#include <Arduino.h>

// Reusable BTS7960B (IBT-2) Dual-PWM H-Bridge Driver for ESP32
// Compatible with both Arduino-ESP32 Core 2.x and Core 3.x LEDC APIs.
class BTS7960Driver {
public:
    BTS7960Driver(int rpwmPin,
                  int lpwmPin,
                  int enablePin,
                  uint8_t rpwmChannel,
                  uint8_t lpwmChannel,
                  bool invertDirection = false);

    // Initializes GPIO and LEDC PWM peripherals; starts safely disabled at 0 PWM.
    void begin(uint32_t pwmFreqHz, uint8_t resolutionBits);

    // Enables or disables the H-bridge outputs (R_EN / L_EN).
    void setEnabled(bool enabled);

    // Sets desired signed target speed in [-255, +255] (applied smoothly via update()).
    void setTarget(int16_t signedPwm);

    // Immediately stops outputs (0 PWM, resets ramp state).
    void stopImmediate();

    // Advances the slew-rate ramp by one control tick and writes hardware PWM.
    void update(int16_t maxStepPerTick);

    int16_t currentPwm() const { return _currentPwm; }
    int16_t targetPwm() const { return _targetPwm; }
    bool isEnabled() const { return _enabled; }

private:
    void applyHardwarePwm(int16_t signedPwm);

    int _rpwmPin;
    int _lpwmPin;
    int _enablePin;
    uint8_t _rpwmCh;
    uint8_t _lpwmCh;
    bool _invert;

    bool _enabled = false;
    int16_t _targetPwm = 0;
    int16_t _currentPwm = 0;
};
