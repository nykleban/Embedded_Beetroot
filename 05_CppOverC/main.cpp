// Тема 5: класи, RAII, this, const, constexpr, шаблони
#include <cstddef>
#include <iostream>

struct PointS { int x = 0; }; // struct: члени public за замовчуванням

class PointC                  // class: члени private за замовчуванням
{
    int x = 0;
public:
    int getX() const { return x; } // const: метод не змінює об'єкт

    PointC& setX(int x)
    {
        this->x = x;  // this->x - поле, x - параметр
        return *this; // дозволяє ланцюжок викликів
    }
};

// RAII: ресурс береться в конструкторі, звільняється в деструкторі
class Buffer
{
public:
    explicit Buffer(size_t size) : data(new int[size]{}), size(size)
    {
        std::cout << "Buffer created\n";
    }

    ~Buffer()
    {
        delete[] data;
        std::cout << "Buffer destroyed\n";
    }

    // Копію забороняємо: інакше два об'єкти зробили б delete[] тієї самої пам'яті
    Buffer(const Buffer&) = delete;
    Buffer& operator=(const Buffer&) = delete;

    int& operator[](size_t i) { return data[i]; }
    size_t getSize() const { return size; }

private:
    int*   data;
    size_t size;
};

// constexpr: рахується під час компіляції, тому годиться для розміру масиву
constexpr int getSize() { return 4 * 2; }

template <typename T>
T maxOf(T a, T b)
{
    return (a > b) ? a : b;
}

// Масив фіксованого розміру без купи. Та сама ідея, що в etl::vector.
template <typename T, size_t Capacity>
class FixedVector
{
public:
    bool push_back(const T& value)
    {
        if (count == Capacity)
            return false; // місця немає
        items[count++] = value;
        return true;
    }

    const T& operator[](size_t i) const { return items[i]; }
    size_t size() const { return count; }

private:
    T      items[Capacity]{};
    size_t count = 0;
};

int main()
{
    PointS s;
    s.x = 5;      // можна, public
    PointC c;
    // c.x = 5;   // помилка компіляції, private
    c.setX(1).setX(7);
    std::cout << "s.x = " << s.x << ", c.x = " << c.getX() << '\n';

    {
        Buffer buffer(10);
        buffer[0] = 42;
        std::cout << "buffer[0] = " << buffer[0] << ", size = " << buffer.getSize() << '\n';
    } // тут деструктор сам звільнить пам'ять

    int arr[getSize()] = {};
    static_assert(getSize() == 8); // перевірка під час компіляції
    std::cout << "array size = " << sizeof(arr) / sizeof(arr[0]) << '\n';

    std::cout << "max int = " << maxOf(3, 7) << ", max double = " << maxOf(2.5, 1.5) << '\n';

    FixedVector<int, 2> vec;
    vec.push_back(10);
    vec.push_back(20);
    std::cout << "third push: " << vec.push_back(30) << ", size = " << vec.size()
              << ", last = " << vec[1] << '\n'; // 0, 2, 20
    return 0;
}
