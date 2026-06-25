#pragma once

#include <Arduino.h>
#include "driver/Potentiometer.h"

#define POT_MIC_PIN A1
#define POT_TREBLE_PIN A2
#define POT_BASS_PIN A3
#define POT_VOLUME_PIN A4

class CommunicationController
{
public:
    CommunicationController(HardwareSerial& serial = Serial1)
        : _serial(serial)
    {
    }

    void begin(unsigned long baudRate = 115200);

    void sendPotentiometers();

    bool shouldSend(unsigned long intervalMs);

private:
    Potentiometer _pot_mic = Potentiometer(POT_MIC_PIN);
    Potentiometer _pot_treble = Potentiometer(POT_TREBLE_PIN);
    Potentiometer _pot_bass = Potentiometer(POT_BASS_PIN);
    Potentiometer _pot_volume = Potentiometer(POT_VOLUME_PIN);

    HardwareSerial &_serial;
    unsigned long _lastSendTime = 0;
};