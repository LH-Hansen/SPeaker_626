#pragma once

#include <Arduino.h>
#include "controller/CommunicationController.h"

void CommunicationController::begin(unsigned long baudRate)
{
    _serial.begin(baudRate);
}

void CommunicationController::sendPotentiometers()
{
    _serial.print(_pot_mic.read());
    _serial.print(',');

    _serial.print(_pot_treble.read());
    _serial.print(',');

    _serial.print(_pot_bass.read());
    _serial.print(',');

    _serial.println(_pot_volume.read());
}

bool CommunicationController::shouldSend(unsigned long intervalMs)
{
    unsigned long now = millis();

    if (now - _lastSendTime >= intervalMs)
    {
        _lastSendTime = now;
        return true;
    }

    return false;
}