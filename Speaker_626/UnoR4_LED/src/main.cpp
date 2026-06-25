#include <Arduino.h>
#include "driver/Spectrum16.h"
#include "driver/LedMatrix8x32.h"
#include "controller/SpectrumVisualizer.h"
#include "controller/LEDController.h"
#include "controller/CommunicationController.h"
#include "config.h"

Spectrum16 spectrum(Config::MIC_PIN, 8000, 256, 12);
LedMatrix8x32 matrix(Config::LED_MATRIX_PIN);

SpectrumVisualizer visualizer(spectrum, matrix, Config::POT_VOLUME_PIN);
LEDController ledController(spectrum);

CommunicationController commController(Serial1);

void setup()
{
    Serial.begin(115200);

    spectrum.setSensitivity(20.0f);

    visualizer.begin();
    ledController.begin();
    commController.begin();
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

    if (commController.shouldSend(20))
    {
        commController.sendPotentiometers();
    }

}
