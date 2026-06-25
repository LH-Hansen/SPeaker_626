#pragma once
#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

class LedMatrix8x32 {
public:
    static const uint8_t WIDTH = 32;
    static const uint8_t HEIGHT = 8;
    static const uint16_t NUM_LEDS = WIDTH * HEIGHT;

    LedMatrix8x32(uint8_t pin);

    void begin();
    void clear();
    void show();

    void setBrightness(uint8_t brightness);
    void drawBar(uint8_t barIndex, uint8_t height);
    void drawBars16(const uint16_t values[16]);

private:
    Adafruit_NeoPixel _leds;

    uint16_t xy(uint8_t x, uint8_t y);
    uint32_t barColor(uint8_t y);
};