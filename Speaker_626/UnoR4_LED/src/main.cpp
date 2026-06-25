#include <Arduino.h>
#include "driver/Spectrum16.h"
#include "driver/LedMatrix8x32.h"
#include "controller/SpectrumVisualizer.h"
#include "controller/LEDController.h"

#define MIC_PIN A0
#define LED_PIN 6
#define VOLUME_PIN A1

Spectrum16 spectrum(MIC_PIN, 8000, 256, 12);
LedMatrix8x32 matrix(LED_PIN);

SpectrumVisualizer visualizer(spectrum, matrix, VOLUME_PIN);
LEDController ledController(spectrum);

void setup()
{
    Serial.begin(115200);

    spectrum.setSensitivity(20.0f);

    visualizer.begin();
    ledController.begin();
}

void loop()
{
    visualizer.update();
    ledController.update();

    static uint32_t lastDebug = 0;

    if (millis() - lastDebug > 250)
    {
        visualizer.printDebug(Serial);
        lastDebug = millis();
    }
}

//this is a test