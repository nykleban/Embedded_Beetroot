// Тема 3: вказівники, посилання, масиви
#include <cstddef>
#include <iostream>

void byValue(int x)      { x = 100; (void)x; } // змінює лише копію
void byReference(int& x) { x = 300; }          // змінює оригінал

void byPointer(int* x)                         // змінює оригінал, якщо адреса є
{
    if (x != nullptr) // вказівник може бути порожнім, перевіряємо
        *x = 200;
}

// Масив передається як вказівник, тому розмір треба передати окремо.
int sum(const int* data, size_t size)
{
    int result = 0;
    for (size_t i = 0; i < size; ++i)
        result += data[i];
    return result;
}

void swapValues(int& a, int& b)
{
    int temp = a;
    a = b;
    b = temp;
}

int main()
{
    // --- & і * ---
    int x = 10;
    int* ptr = &x; // адреса x
    *ptr = 20;     // запис за адресою, тобто в x
    std::cout << "x = " << x << '\n'; // 20

    // --- арифметика вказівників ---
    int arr[] = { 1, 2, 3, 4, 5 };
    const size_t size = sizeof(arr) / sizeof(arr[0]);

    int* p = arr; // адреса першого елемента
    ++p;          // зсув на sizeof(int) = 4 байти, а не на 1
    std::cout << "*p = " << *p << '\n';                              // 2
    std::cout << "arr[3] = " << arr[3] << ", *(arr + 3) = " << *(arr + 3) << '\n';
    std::cout << "sum = " << sum(arr, size) << '\n';                 // 15

    // --- const: читай справа наліво ---
    int a = 1;
    int b = 2;

    const int* p1 = &a;       // дані не можна, адресу можна
    p1 = &b;
    // *p1 = 5;               // помилка компіляції

    int* const p2 = &a;       // адресу не можна, дані можна
    *p2 = 5;
    // p2 = &b;               // помилка компіляції

    const int* const p3 = &a; // не можна нічого
    std::cout << "*p1 = " << *p1 << ", *p2 = " << *p2 << ", *p3 = " << *p3 << '\n';

    // --- посилання ---
    int& ref = a; // друге ім'я для a
    ref = b;      // це НЕ перенаправлення, а запис a = b
    std::cout << "a = " << a << '\n'; // 2

    // --- передача у функції ---
    int v = 1;
    byValue(v);
    std::cout << "byValue:     " << v << '\n'; // 1
    byPointer(&v);
    std::cout << "byPointer:   " << v << '\n'; // 200
    byPointer(nullptr);                        // безпечно завдяки перевірці
    byReference(v);
    std::cout << "byReference: " << v << '\n'; // 300

    int m = 1;
    int n = 2;
    swapValues(m, n);
    std::cout << "swap: " << m << ' ' << n << '\n'; // 2 1
    return 0;
}
