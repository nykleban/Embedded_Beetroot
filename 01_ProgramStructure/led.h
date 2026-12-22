#pragma once // захист від повторного включення

// Оголошення (declaration): що модуль вміє, без реалізації.
namespace led
{
    void init(int pin);
    void toggle();
    bool isOn();
}
