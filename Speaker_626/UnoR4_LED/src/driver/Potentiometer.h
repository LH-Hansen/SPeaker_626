#pragma once

#include <Arduino.h>

class Potentiometer
{

public:
    Potentiometer(int pin)
        : _pin(pin)
    {
        pinMode(_pin, INPUT);
    }

    int read()
    {
        return analogRead(_pin);
    }
    
private:
    int _pin;
};