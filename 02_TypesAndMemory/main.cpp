// Тема 2: типи даних, вирівнювання, переповнення, стек і купа
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <memory>

// ---------- Вправа 1: перевпорядкувати поля ----------
struct Example          // варіант з уроку
{
    char a;             // 1 байт + 3 байти заповнення
    int  b;             // 4 байти
    char c;             // 1 байт + 3 байти заповнення
};

struct ExampleOptimized // спочатку найбільші поля
{
    int  b;             // 4 байти
    char a;             // 1 байт
    char c;             // 1 байт + 2 байти заповнення
};

// Експеримент: додаємо нові поля
struct SensorBad
{
    uint8_t  id;        // 1 + 7 заповнення
    double   value;     // 8
    uint8_t  status;    // 1 + 3 заповнення
    uint32_t timestamp; // 4
    uint16_t crc;       // 2 + 6 заповнення
};

struct SensorGood
{
    double   value;     // 8
    uint32_t timestamp; // 4
    uint16_t crc;       // 2
    uint8_t  id;        // 1
    uint8_t  status;    // 1, заповнення немає
};

// ---------- Вправа 2: переповнення ----------
void overflowDemo()
{
    uint8_t counter = 255;
    ++counter; // 255 + 1 = 256, у 8 біт не влазить, тому 0
    std::cout << "uint8_t 255 + 1 = " << static_cast<int>(counter) << '\n';

    // Реальна помилка: сума двох показів датчика не влазить в uint8_t.
    uint8_t s1 = 200;
    uint8_t s2 = 100;
    uint8_t  wrongSum = static_cast<uint8_t>(s1 + s2);  // 300 - 256 = 44
    uint16_t rightSum = static_cast<uint16_t>(s1 + s2); // 300
    std::cout << "wrong average = " << wrongSum / 2 << '\n'; // 22
    std::cout << "right average = " << rightSum / 2 << '\n'; // 150

    // Ще одна пастка: такий цикл не закінчиться ніколи,
    // бо i ніколи не досягне 256:
    // for (uint8_t i = 0; i < 256; ++i) { }
}

// ---------- Вправа 3: витік пам'яті ----------
void createLeak()
{
    int* ptr = new int[100]; // масив лежить у купі
    ptr[0] = 1;
}   // ptr був на стеку і зник, а масив у купі лишився.
    // Адреси більше немає, тож delete[] викликати вже нема для чого.

void noLeakManual()
{
    int* ptr = new int[100];
    ptr[0] = 1;
    delete[] ptr; // new[] завжди в парі з delete[]
}

void noLeakRaii()
{
    auto ptr = std::make_unique<int[]>(100); // звільниться автоматично
    ptr[0] = 1;
}

// ---------- Області пам'яті ----------
int globalInit = 5;  // сегмент даних
int globalZero;      // BSS, автоматично дорівнює 0

int countCalls()
{
    static int calls = 0; // живе всю програму, а не до кінця функції
    return ++calls;
}

int main()
{
    std::cout << "sizeof(int) = " << sizeof(int)
              << ", sizeof(int32_t) = " << sizeof(int32_t)
              << ", sizeof(size_t) = " << sizeof(size_t) << '\n';
    std::cout << "alignof(int) = " << alignof(int) << "\n\n";

    std::cout << "Example          = " << sizeof(Example) << " bytes\n";
    std::cout << "ExampleOptimized = " << sizeof(ExampleOptimized) << " bytes\n";
    std::cout << "SensorBad        = " << sizeof(SensorBad) << " bytes\n";
    std::cout << "SensorGood       = " << sizeof(SensorGood) << " bytes\n\n";

    overflowDemo();

    // createLeak(); // розкоментуй, лише щоб побачити витік
    noLeakManual();
    noLeakRaii();

    countCalls();
    countCalls();
    std::cout << "\ncountCalls = " << countCalls() << '\n'; // 3
    std::cout << "globalInit = " << globalInit << ", globalZero = " << globalZero << '\n';
    return 0;
}
