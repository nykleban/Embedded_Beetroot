// Тема 4: struct, union, enum, бітові поля, побітові операції
#include <bitset>
#include <cstdint>
#include <iostream>

// enum class безпечніший за enum: не перетворюється на int сам
enum class Color { Red, Green, Blue };

// Усі члени union лежать в одній пам'яті.
union Value
{
    uint32_t number;
    float    real;
};

// Дата з уроку: 3 + 6 + 5 + 8 = 22 біти, влазить у 4 байти
struct Date
{
    unsigned int weekDay  : 3; // 0-6
    unsigned int monthDay : 6; // 1-31
    unsigned int month    : 5; // 1-12
    unsigned int year     : 8; // 0-99
};

// Та сама дата, але в одному uint32_t. Так працюють з регістрами.
constexpr uint32_t WEEKDAY_POS  = 0;
constexpr uint32_t MONTHDAY_POS = 3;
constexpr uint32_t MONTH_POS    = 9;
constexpr uint32_t YEAR_POS     = 14;

constexpr uint32_t WEEKDAY_MASK = 0b111u    << WEEKDAY_POS;
constexpr uint32_t MONTH_MASK   = 0b11111u  << MONTH_POS;

uint32_t setField(uint32_t reg, uint32_t mask, uint32_t pos, uint32_t value)
{
    reg &= ~mask;                // 1. очистити біти поля
    reg |= (value << pos) & mask; // 2. записати нове значення
    return reg;
}

uint32_t getField(uint32_t reg, uint32_t mask, uint32_t pos)
{
    return (reg & mask) >> pos;
}

void show(const char* text, uint8_t value)
{
    std::cout << text << std::bitset<8>(value) << '\n';
}

int main()
{
    // --- enum ---
    Color color = Color::Green;
    std::cout << "Color = " << static_cast<int>(color) << '\n'; // 1

    // --- union ---
    Value value{};
    value.number = 42;
    std::cout << "union number = " << value.number
              << ", size = " << sizeof(Value) << '\n'; // 4, а не 8
    value.real = 1.5f; // number перезаписано, читати його вже не можна
    std::cout << "union real = " << value.real << '\n';

    // --- бітові поля ---
    Date today{};
    today.weekDay = 2;
    today.monthDay = 23;
    today.month = 12;
    today.year = 26;
    std::cout << "Date: " << today.monthDay << '.' << today.month << '.' << today.year
              << ", size = " << sizeof(Date) << '\n'; // 4

    // --- чотири основні операції з бітом ---
    uint8_t reg = 0b00000001;
    const uint8_t LED = 1u << 3;               // 00001000

    reg |= LED;                                // встановити
    show("set:    ", reg);
    std::cout << "is set: " << ((reg & LED) != 0) << '\n'; // перевірити
    reg ^= LED;                                // інвертувати
    show("toggle: ", reg);
    reg |= LED;
    reg &= static_cast<uint8_t>(~LED);         // скинути
    show("clear:  ", reg);

    // --- змінити день тижня в одному uint32_t ---
    uint32_t date = (2u << WEEKDAY_POS) | (23u << MONTHDAY_POS)
                  | (12u << MONTH_POS) | (26u << YEAR_POS);
    date = setField(date, WEEKDAY_MASK, WEEKDAY_POS, 1); // вівторок
    std::cout << "weekday = " << getField(date, WEEKDAY_MASK, WEEKDAY_POS)
              << ", month = " << getField(date, MONTH_MASK, MONTH_POS) << '\n'; // 1, 12
    return 0;
}
