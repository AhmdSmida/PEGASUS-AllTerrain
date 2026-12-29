#include "BTS7960Driver.h"

#if defined(ESP_ARDUINO_VERSION_MAJOR) && (ESP_ARDUINO_VERSION_MAJOR >= 3)
#define PEGASUS_ESP32_CORE_V3 1
#else
#define PEGASUS_ESP32_CORE_V3 0
#endif

BTS7960Driver::BTS7960Driver(int rpwmPin,
                             int lpwmPin,
                             int enablePin,
                             uint8_t rpwmChannel,
                             uint8_t lpwmChannel,
                             bool invertDirection)
    : _rpwmPin(rpwmPin),
      _lpwmPin(lpwmPin),
      _enablePin(enablePin),
      _rpwmCh(rpwmChannel),
      _lpwmCh(lpwmChannel),
      _invert(invertDirection) {}

void BTS7960Driver::begin(uint32_t pwmFreqHz, uint8_t resolutionBits) {
    pinMode(_enablePin, OUTPUT);
    digitalWrite(_enablePin, LOW);
    _enabled = false;

#if PEGASUS_ESP32_CORE_V3
    ledcAttach(_rpwmPin, pwmFreqHz, resolutionBits);
    ledcAttach(_lpwmPin, pwmFreqHz, resolutionBits);
    ledcWrite(_rpwmPin, 0);
    ledcWrite(_lpwmPin, 0);
#else
    ledcSetup(_rpwmCh, pwmFreqHz, resolutionBits);
    ledcSetup(_lpwmCh, pwmFreqHz, resolutionBits);
    ledcAttachPin(_rpwmPin, _rpwmCh);
    ledcAttachPin(_lpwmPin, _lpwmCh);
    ledcWrite(_rpwmCh, 0);
    ledcWrite(_lpwmCh, 0);
#endif

    _targetPwm = 0;
    _currentPwm = 0;
}

void BTS7960Driver::setEnabled(bool enabled) {
    _enabled = enabled;
    if (!_enabled) {
        applyHardwarePwm(0);
        _targetPwm = 0;
        _currentPwm = 0;
    }
    digitalWrite(_enablePin, _enabled ? HIGH : LOW);
}

void BTS7960Driver::setTarget(int16_t signedPwm) {
    if (signedPwm > 255) {
        signedPwm = 255;
    } else if (signedPwm < -255) {
        signedPwm = -255;
    }
    _targetPwm = signedPwm;
}

void BTS7960Driver::stopImmediate() {
    _targetPwm = 0;
    _currentPwm = 0;
    applyHardwarePwm(0);
}

void BTS7960Driver::update(int16_t maxStepPerTick) {
    if (!_enabled) {
        applyHardwarePwm(0);
        return;
    }

    int16_t step = (maxStepPerTick <= 0) ? 255 : maxStepPerTick;
    int16_t delta = _targetPwm - _currentPwm;

    if (delta > step) {
        _currentPwm += step;
    } else if (delta < -step) {
        _currentPwm -= step;
    } else {
        _currentPwm = _targetPwm;
    }

    applyHardwarePwm(_currentPwm);
}

void BTS7960Driver::applyHardwarePwm(int16_t signedPwm) {
    int16_t effective = _invert ? static_cast<int16_t>(-signedPwm) : signedPwm;

    uint8_t rDuty = 0;
    uint8_t lDuty = 0;

    // Strict mutual exclusion: RPWM and LPWM are never non-zero simultaneously.
    if (effective > 0) {
        rDuty = static_cast<uint8_t>(effective > 255 ? 255 : effective);
        lDuty = 0;
    } else if (effective < 0) {
        int16_t mag = static_cast<int16_t>(-effective);
        rDuty = 0;
        lDuty = static_cast<uint8_t>(mag > 255 ? 255 : mag);
    }

#if PEGASUS_ESP32_CORE_V3
    ledcWrite(_rpwmPin, rDuty);
    ledcWrite(_lpwmPin, lDuty);
#else
    ledcWrite(_rpwmCh, rDuty);
    ledcWrite(_lpwmCh, lDuty);
#endif
}
