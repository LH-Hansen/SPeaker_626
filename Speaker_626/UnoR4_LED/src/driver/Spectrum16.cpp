#include "Spectrum16.h"
#include <math.h>

const float Spectrum16::_freqs[Spectrum16::BANDS] = {
    80, 120, 180, 250,
    350, 500, 700, 900,
    1200, 1500, 1800, 2200,
    2600, 3000, 3400, 3800
};

Spectrum16::Spectrum16(
    uint8_t analogPin,
    uint16_t sampleRate,
    uint16_t samples,
    uint8_t adcBits
) {
    _pin = analogPin;
    _sampleRate = sampleRate;
    _samples = samples;
    _adcBits = adcBits;
    _adcMax = (1 << adcBits) - 1;
    _sensitivity = 8.0f;

    _rawMin = 0;
    _rawMax = 0;
    _dc = 0;
}

void Spectrum16::begin()
{
    analogReadResolution(_adcBits);
    pinMode(_pin, INPUT);
}

void Spectrum16::setSensitivity(float sensitivity) {
    _sensitivity = sensitivity;
}

bool Spectrum16::read(uint16_t out[BANDS]) {
    static float buffer[256];

    if (_samples > 256) {
        return false;
    }

    uint32_t periodUs = 1000000UL / _sampleRate;
    uint32_t nextSample = micros();

    float dcSum = 0;
    _rawMin = _adcMax;
    _rawMax = 0;

    for (uint16_t i = 0; i < _samples; i++) {
        while ((int32_t)(micros() - nextSample) < 0) {}

        uint16_t raw = analogRead(_pin);

        buffer[i] = raw;
        dcSum += raw;

        if (raw < _rawMin) _rawMin = raw;
        if (raw > _rawMax) _rawMax = raw;

        nextSample += periodUs;
    }

    float dc = dcSum / _samples;
    _dc = (uint16_t)dc;

    for (uint8_t i = 0; i < BANDS; i++) {
        float magnitude = goertzel(_freqs[i], buffer, dc);
        float scaled = magnitude / _sensitivity;

        out[i] = constrain((uint16_t)scaled, 0, 1023);
    }

    return true;
}

float Spectrum16::getBandFrequency(uint8_t index) {
    if (index >= BANDS) {
        return 0.0f;
    }

    return _freqs[index];
}

const float* Spectrum16::getBandFrequencies() {
    return _freqs;
}

float Spectrum16::goertzel(float freq, const float* samples, float dc) {
    float k = 0.5f + ((_samples * freq) / _sampleRate);
    float omega = (2.0f * PI * k) / _samples;
    float coeff = 2.0f * cosf(omega);

    float q0 = 0;
    float q1 = 0;
    float q2 = 0;

    for (uint16_t i = 0; i < _samples; i++) {
        float x = samples[i] - dc;

        q0 = coeff * q1 - q2 + x;
        q2 = q1;
        q1 = q0;
    }

    float power = q1 * q1 + q2 * q2 - coeff * q1 * q2;

    return sqrtf(power);
}

uint16_t Spectrum16::getRawMin() const {
    return _rawMin;
}

uint16_t Spectrum16::getRawMax() const {
    return _rawMax;
}

uint16_t Spectrum16::getDc() const {
    return _dc;
}

uint16_t Spectrum16::getPeakToPeak() const {
    return _rawMax - _rawMin;
}