#pragma once
#include <Arduino.h>
#include "driver/Spectrum16.h"
#include "driver/LedMatrix8x32.h"

class SpectrumVisualizer {
public:
    SpectrumVisualizer(
        Spectrum16& spectrum,
        LedMatrix8x32& matrix,
        uint8_t volumePin
    );

    void begin();
    void update();
    void printDebug(Stream& serial);
    const uint16_t* getBands() const;
    uint16_t getBand(uint8_t index) const;
    float getBandFrequency(uint8_t index) const;

private:
    Spectrum16& _spectrum;
    LedMatrix8x32& _matrix;

    uint8_t _volumePin;
    uint16_t _bands[Spectrum16::BANDS];
    uint16_t _smoothBands[Spectrum16::BANDS];

    uint32_t _lastUpdate;
    uint16_t _lastPot;
};