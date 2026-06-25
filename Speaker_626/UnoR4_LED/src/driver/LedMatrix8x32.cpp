#include "LedMatrix8x32.h"
#include <math.h>

LedMatrix8x32::LedMatrix8x32(uint8_t pin)
    : _leds(NUM_LEDS, pin, NEO_GRB + NEO_KHZ800) {}

void LedMatrix8x32::begin()
{
    _leds.begin();
    _leds.setBrightness(10);
    clear();
    show();
}

void LedMatrix8x32::clear()
{
    _leds.clear();
}

void LedMatrix8x32::show()
{
    _leds.show();
}

void LedMatrix8x32::setBrightness(uint8_t brightness)
{
    _leds.setBrightness(brightness);
}

// void LedMatrix8x32::drawBars16(const uint16_t values[16])
// {
//     clear();

//     const float gain[16] = {
//     1.5, 1.5, 1.5, 1.5,
//     1.4, 1.2, 1.0, 1.0,
//     1.0, 1.0, 1.0, 1.0,
//     1.0, 0.8, 1.0, 1.0
// };

// const uint16_t noiseFloor[16] = {
//     30, 30, 30, 30,
//     30, 30, 30, 80,
//     30, 30, 30, 30,
//     30, 280, 30, 30
// };

//     for (uint8_t i = 0; i < 16; i++)
//     {
//         int v = values[i] - noiseFloor[i];
//         if (v < 0)
//             v = 0;

//         v = v * gain[i];
//         v = constrain(v, 0, 600);
// uint8_t height = map(v, 0, 600, 0, HEIGHT);

//         drawBar(i, height);
//     }

//     show();
// }

void LedMatrix8x32::drawBars16(const uint16_t values[16])
{
    clear();

    static float smoothed[16] = {0};

    const uint16_t noiseFloor[16] = {
        40, 40, 50, 60,
        70, 120, 80, 80,
        60, 70, 70, 60,
        40, 220, 30, 30
    };

    const uint16_t bandMax[16] = {
        250, 250, 250, 350,
        450, 900, 600, 600,
        300, 300, 350, 300,
        250, 300, 120, 120
    };

    for (uint8_t i = 0; i < 16; i++)
    {
        int v = values[i] - noiseFloor[i];
        if (v < 0) v = 0;

        float normalized = (float)v / (float)(bandMax[i] - noiseFloor[i]);
        normalized = constrain(normalized, 0.0f, 1.0f);

        // Slight curve: makes weak bars more visible without instantly maxing strong bars
        normalized = sqrt(normalized);

        if (normalized > smoothed[i])
{
    smoothed[i] = normalized;
}
else
{
    smoothed[i] = smoothed[i] * 0.20f + normalized * 0.80f;
}

        uint8_t height = smoothed[i] * HEIGHT;
        drawBar(i, height);
    }

    show();
}

void LedMatrix8x32::drawBar(uint8_t barIndex, uint8_t height)
{
    if (barIndex >= 16)
        return;
    if (height > HEIGHT)
        height = HEIGHT;

    uint8_t x0 = barIndex * 2;
    uint8_t x1 = x0 + 1;

    for (uint8_t y = 0; y < height; y++)
    {
        uint8_t matrixY = HEIGHT - 1 - y;

        _leds.setPixelColor(xy(x0, matrixY), barColor(y));
        _leds.setPixelColor(xy(x1, matrixY), barColor(y));
    }
}

uint16_t LedMatrix8x32::xy(uint8_t x, uint8_t y)
{
    if (x % 2 == 0)
    {
        return x * HEIGHT + (HEIGHT - 1 - y);
    }
    else
    {
        return x * HEIGHT + y;
    }
}

uint32_t LedMatrix8x32::barColor(uint8_t y)
{
    if (y < 3)
    {
        return _leds.Color(0, 25, 0);
    }

    if (y < 6)
    {
        return _leds.Color(25, 12, 0);
    }

    return _leds.Color(30, 0, 0);
}