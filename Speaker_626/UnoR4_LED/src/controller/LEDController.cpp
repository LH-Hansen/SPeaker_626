#include "LEDController.h"

LEDController::LEDController(Spectrum16& spectrum)
    : _spectrum(spectrum)
{
}

void LEDController::begin()
{
    _spectrum.begin();

    _ledStripInfinity.begin();
    _ledStripInfinity.setBrightness(10);

    for (int i = 0; i < sizeof(_ledStripsBass) / sizeof(_ledStripsBass[0]); i++)
    {
        _ledStripsBass[i].begin();
        _ledStripsBass[i].setBrightness(10);
        _ledStripsBass[i].fill(_ledStripsBass[i].Color(0, 0, 128));
        _ledStripsBass[i].show();
    }

    for (int i = 0; i < sizeof(_ledStripsDiscant) / sizeof(_ledStripsDiscant[0]); i++)
    {
        _ledStripsDiscant[i].begin();
        _ledStripsDiscant[i].setBrightness(10);
        _ledStripsDiscant[i].fill(_ledStripsDiscant[i].Color(128, 0, 128));
        _ledStripsDiscant[i].show();
    }

    for (int i = 0; i < NUM_INFINITY_LEDS; i++)
    {
        float t = (float)i / (NUM_INFINITY_LEDS - 1);

        uint8_t red = (uint8_t)(128 * (1.0f - t));
        uint8_t green = (uint8_t)(128 * t);
        uint8_t blue = 128;

        _pixelsInfinity[i] = _ledStripInfinity.Color(red, green, blue);
        _ledStripInfinity.setPixelColor(i, _pixelsInfinity[i]);
    }

    _ledStripInfinity.show();

    _lastUpdate = 0;
}

void LEDController::update()
{
    if (!_spectrum.read(_bands))
    {
        return;
    }

    float bass = getBass();
    float discant = getDiscant();

    updateInfinity();
    updateBass(bass);
    updateDiscant(discant);
}

float LEDController::getBass()
{
    uint16_t bass =
        _bands[0] +
        _bands[1] +
        _bands[2] +
        _bands[3];

    bass /= 4;

    return constrain(map(bass, 0, 1023, 0, 255), 0, 255);
}

float LEDController::getDiscant()
{
    uint16_t discant =
        _bands[10] +
        _bands[11] +
        _bands[12] +
        _bands[13] +
        _bands[14] +
        _bands[15];

    discant /= 6;

    return constrain(map(discant, 0, 1023, 0, 255), 0, 255);
}

void LEDController::updateBass(float bass)
{
    float scale = bass / 255.0f;
    uint8_t brightness = (uint8_t)(128 * scale);

    for (int i = 0; i < sizeof(_ledStripsBass) / sizeof(_ledStripsBass[0]); i++)
    {
        _ledStripsBass[i].fill(_ledStripsBass[i].Color(0, 0, brightness));
        _ledStripsBass[i].show();
    }
}

void LEDController::updateDiscant(float discant)
{
    float scale = discant / 255.0f;
    uint8_t brightness = (uint8_t)(128 * scale);

    for (int i = 0; i < sizeof(_ledStripsDiscant) / sizeof(_ledStripsDiscant[0]); i++)
    {
        _ledStripsDiscant[i].fill(_ledStripsDiscant[i].Color(brightness, 0, brightness));
        _ledStripsDiscant[i].show();
    }
}

void LEDController::updateInfinity()
{
    unsigned long now = millis();

    if (now - _lastUpdate < SHIFT_INTERVAL_MS)
    {
        return;
    }

    _lastUpdate = now;

    uint32_t last = _pixelsInfinity[NUM_INFINITY_LEDS - 1];

    for (int i = NUM_INFINITY_LEDS - 1; i > 0; i--)
    {
        _pixelsInfinity[i] = _pixelsInfinity[i - 1];
        _ledStripInfinity.setPixelColor(i, _pixelsInfinity[i]);
    }

    _pixelsInfinity[0] = last;
    _ledStripInfinity.setPixelColor(0, last);

    _ledStripInfinity.show();
}