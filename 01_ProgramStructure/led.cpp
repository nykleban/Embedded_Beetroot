#include "led.h"
#include <iostream>

namespace led
{
    namespace
    {
        int  ledPin = -1;
        bool state = false;
    }

    void init(int pin)
    {
        ledPin = pin;
        state = false;
        std::cout << "[led] init, pin " << ledPin << '\n';
    }

    void toggle()
    {
        state = !state;
    }

    bool isOn()
    {
        return state;
    }
}
