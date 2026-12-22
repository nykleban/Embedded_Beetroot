// Тема 1: структура програми, препроцесор, простори імен
#include <iostream>
#include "led.h"

#define LED_PIN 13
#define SQUARE(x) ((x) * (x))
#define BAD_SQUARE(x) x * x

#define ENABLE_LOG

#ifdef ENABLE_LOG
    #define LOG(msg) std::cout << "[log] " << msg << '\n'
#else
    #define LOG(msg)
#endif

 namespace uart { void send() { std::cout << "uart::send\n"; } }
namespace spi  { void send() { std::cout << "spi::send\n"; } }

int main()
{
    LOG("start");

    led::init(LED_PIN);
    led::toggle();
    std::cout << "LED is " << (led::isOn() ? "ON" : "OFF") << '\n';

    std::cout << "SQUARE(2 + 3)     = " << SQUARE(2 + 3) << '\n';     // ((2 + 3) * (2 + 3)) = 25
    std::cout << "BAD_SQUARE(2 + 3) = " << (BAD_SQUARE(2 + 3)) << '\n'; // 2 + 3 * 2 + 3 = 11

    uart::send();
    spi::send();
    return 0;
}
