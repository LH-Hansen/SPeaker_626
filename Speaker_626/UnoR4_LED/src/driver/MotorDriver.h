#pragma once

#include <Arduino.h>

class MotorDriver{
    public:
    MotorDriver(int pin1, int pin2)
        : _pin1(pin1), _pin2(pin2)
    {
        pinMode(_pin1, OUTPUT);
        pinMode(_pin2, OUTPUT);
    }

    void begin()
    {
        digitalWrite(_pin1, LOW);
        digitalWrite(_pin2, LOW);
    }

    void up()
    {
        digitalWrite(_pin1, HIGH);
        digitalWrite(_pin2, LOW);
    }

    void down()
    {
        digitalWrite(_pin1, LOW);
        digitalWrite(_pin2, HIGH);
    }

    void stop()
    {
        digitalWrite(_pin1, LOW);
        digitalWrite(_pin2, LOW);
    }

    private:
        int _pin1;
        int _pin2;
};