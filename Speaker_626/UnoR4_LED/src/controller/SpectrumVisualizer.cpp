#include "controller/SpectrumVisualizer.h"

SpectrumVisualizer::SpectrumVisualizer(
    Spectrum16& spectrum,
    LedMatrix8x32& matrix,
    uint8_t volumePin
) : _spectrum(spectrum),
    _matrix(matrix),
    _volumePin(volumePin),
    _lastUpdate(0),
    _lastPot(0)
{
    memset(_bands, 0, sizeof(_bands));
    memset(_smoothBands, 0, sizeof(_smoothBands));
}

void SpectrumVisualizer::begin() {
    pinMode(_volumePin, INPUT);

    _spectrum.begin();
    _matrix.begin();
}

void SpectrumVisualizer::update() {
    const uint16_t refreshMs = 50;

    if (millis() - _lastUpdate < refreshMs) {
        return;
    }

    _lastUpdate = millis();

    if (!_spectrum.read(_bands)) {
        return;
    }

    _lastPot = analogRead(_volumePin);

    float knob = _lastPot / 4095.0f;

    float volumeScale = 0.2f + knob * 3.0f;

    for (uint8_t i = 0; i < Spectrum16::BANDS; i++) {
        uint16_t scaled = constrain(
            (uint16_t)(_bands[i] * volumeScale),
            0,
            1023
        );

        if (scaled > _smoothBands[i]) {
            _smoothBands[i] = (_smoothBands[i] * 2 + scaled) / 3;
        } else {
            _smoothBands[i] = (_smoothBands[i] * 7 + scaled) / 8;
        }
    }

    _matrix.drawBars16(_smoothBands);
}



void SpectrumVisualizer::printDebug(Stream& serial) {
    serial.print("POT:");
    serial.print(_lastPot);

    serial.print(" MIN:");
    serial.print(_spectrum.getRawMin());

    serial.print(" MAX:");
    serial.print(_spectrum.getRawMax());

    serial.print(" DC:");
    serial.print(_spectrum.getDc());

    serial.print(" PP:");
    serial.print(_spectrum.getPeakToPeak());

    serial.print(" | ");

    for (uint8_t i = 0; i < Spectrum16::BANDS; i++) {
        serial.print(_smoothBands[i]);

        if (i < Spectrum16::BANDS - 1) {
            serial.print(",");
        }
    }

    serial.println();
}

const uint16_t* SpectrumVisualizer::getBands() const {
    return _smoothBands;
}

uint16_t SpectrumVisualizer::getBand(uint8_t index) const {
    if (index >= Spectrum16::BANDS) {
        return 0;
    }

    return _smoothBands[index];
}

float SpectrumVisualizer::getBandFrequency(uint8_t index) const {
    return Spectrum16::getBandFrequency(index);
}