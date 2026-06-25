#pragma once
#include <Arduino.h>

class Spectrum16 {
public:
    static const uint8_t BANDS = 16;

    Spectrum16(
        uint8_t analogPin,
        uint16_t sampleRate = 8000,
        uint16_t samples = 128,
        uint8_t adcBits = 10
    );

    void begin();
    bool read(uint16_t out[BANDS]);

    static float getBandFrequency(uint8_t index);
    static const float* getBandFrequencies();

    uint16_t getRawMin() const;
    uint16_t getRawMax() const;
    uint16_t getDc() const;
    uint16_t getPeakToPeak() const;

    void setSensitivity(float sensitivity);

private:
    uint8_t _pin;
    uint16_t _sampleRate;
    uint16_t _samples;
    uint8_t _adcBits;
    uint16_t _adcMax;
    float _sensitivity;

    uint16_t _rawMin;
    uint16_t _rawMax;
    uint16_t _dc;

    static const float _freqs[BANDS];

    float goertzel(float freq, const float* samples, float dc);
};