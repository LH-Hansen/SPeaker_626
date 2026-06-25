#pragma once

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_NeoPixel.h>
#include "driver/Spectrum16.h"

class LEDController 
{
public:
    LEDController(Spectrum16& spectrum);

    void begin();
    void update();

private:
    Spectrum16& _spectrum;
    uint16_t _bands[Spectrum16::BANDS];

    float getBass();
    float getDiscant();

    void updateInfinity();
    void updateBass(float bass);
    void updateDiscant(float discant);

    static const unsigned long SHIFT_INTERVAL_MS = 80;

    static const uint8_t PIN_INFINITY = 5;
    static const uint16_t NUM_INFINITY_LEDS = 46;
    uint32_t _pixelsInfinity[NUM_INFINITY_LEDS];

    static const uint8_t PIN_DISCANT_L = 7;
    static const uint8_t PIN_DISCANT_R = 8;
    static const uint16_t NUM_DISCANT_LEDS = 13;

    static const uint8_t PIN_BASS_R = 9;
    static const uint8_t PIN_BASS_L = 10;
    static const uint16_t NUM_BASS_LEDS = 33;

    unsigned long _lastUpdate = 0;

    Adafruit_NeoPixel _ledStripsBass[2] = {
        Adafruit_NeoPixel(NUM_BASS_LEDS, PIN_BASS_L, NEO_GRB + NEO_KHZ800),
        Adafruit_NeoPixel(NUM_BASS_LEDS, PIN_BASS_R, NEO_GRB + NEO_KHZ800)
    };

    Adafruit_NeoPixel _ledStripsDiscant[2] = {
        Adafruit_NeoPixel(NUM_DISCANT_LEDS, PIN_DISCANT_L, NEO_GRB + NEO_KHZ800),
        Adafruit_NeoPixel(NUM_DISCANT_LEDS, PIN_DISCANT_R, NEO_GRB + NEO_KHZ800)
    };

    Adafruit_NeoPixel _ledStripInfinity =
        Adafruit_NeoPixel(NUM_INFINITY_LEDS, PIN_INFINITY, NEO_GRB + NEO_KHZ800);
};