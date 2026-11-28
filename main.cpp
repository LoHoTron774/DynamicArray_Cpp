#include "dynamic_array.h"

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include <utility>

#ifdef _WIN32
#include <windows.h>
#endif

static_assert(std::is_same<decltype(std::declval<DynamicArray&>()[0]), int&>::value,
              "operator[] для неконстантного объекта должен возвращать int&");
static_assert(std::is_same<decltype(std::declval<const DynamicArray&>()[0]), const int&>::value,
              "operator[] для константного объекта должен возвращать const int&");

void print(const char* title, const DynamicArray& array) {
    std::cout << title << ": [";
    for (std::size_t i = 0; i < array.size(); ++i) {
        std::cout << (i > 0 ? ", " : "") << array[i];
    }
    std::cout << "] размер=" << array.size() << " вместимость=" << array.capacity() << "\n";
}

long long sumOf(const DynamicArray& array) {
    long long sum = 0;
    for (std::size_t i = 0; i < array.size(); ++i) {
        sum += array[i];
    }
    return sum;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    std::cout << "=== 1. Пустой массив ===\n";
    DynamicArray empty;
    print("пустой", empty);
    std::cout << "empty() = " << std::boolalpha << empty.empty() << "\n";
    try {
        empty.at(0);
    } catch (const std::out_of_range& e) {
        std::cout << "at(0) на пустом массиве: " << e.what() << "\n";
    }
    try {
        empty.erase(0);
    } catch (const std::out_of_range& e) {
        std::cout << "erase(0) на пустом массиве: " << e.what() << "\n";
    }

    std::cout << "\n=== 2. Рост вместимости (30 вызовов push_back) ===\n";
    DynamicArray grow(1);
    for (int i = 0; i < 30; ++i) {
        grow.push_back(i);
        std::cout << "размер=" << grow.size() << " вместимость=" << grow.capacity() << "\n";
    }

    std::cout << "\n=== 3. Нулевая начальная вместимость ===\n";
    DynamicArray zero(0);
    print("до добавления", zero);
    zero.push_back(42);
    print("после push_back", zero);

    std::cout << "\n=== 4. Единственный элемент ===\n";
    DynamicArray single;
    single.push_back(7);
    print("массив", single);
    single.erase(0);
    print("после удаления", single);
    try {
        single.erase(0);
    } catch (const std::out_of_range& e) {
        std::cout << "повторное удаление: " << e.what() << "\n";
    }

    std::cout << "\n=== 5. Вставка и удаление ===\n";
    DynamicArray a(2);
    a.push_back(10);
    a.push_back(20);
    a.push_back(30);
    print("a", a);
    a.insert(0, 5);
    print("вставка в начало", a);
    a.insert(2, 15);
    print("вставка в середину", a);
    a.insert(a.size(), 99);
    print("вставка в позицию, равную размеру (как push_back)", a);
    try {
        a.insert(a.size() + 1, 1);
    } catch (const std::out_of_range& e) {
        std::cout << "вставка за границей: " << e.what() << "\n";
    }
    a.erase(a.size() - 1);
    print("удаление последнего", a);
    a.erase(0);
    print("удаление первого", a);
    try {
        a.erase(a.size());
    } catch (const std::out_of_range& e) {
        std::cout << "удаление в позиции, равной размеру: " << e.what() << "\n";
    }

    std::cout << "\n=== 6. Доступ: operator[] и at() ===\n";
    a[1] = 111;
    a.at(2) = 222;
    print("после записи", a);
    try {
        a.at(a.size());
    } catch (const std::out_of_range& e) {
        std::cout << "at(size): " << e.what() << "\n";
    }

    std::cout << "\n=== 7. Независимость копии ===\n";
    DynamicArray original;
    for (int i = 1; i <= 5; ++i) {
        original.push_back(i);
    }
    DynamicArray copy(original);
    copy[0] = 100;
    copy.push_back(6);
    copy.erase(1);
    print("оригинал", original);
    print("копия   ", copy);

    DynamicArray assigned(1);
    assigned.push_back(-1);
    assigned = original;
    assigned[4] = 500;
    print("оригинал", original);
    print("присвоенный", assigned);

    std::cout << "\n=== 8. Присваивание самому себе ===\n";
    DynamicArray& self = original;
    original = self;
    print("оригинал после самоприсваивания", original);

    std::cout << "\n=== 9. Резервирование ===\n";
    DynamicArray r;
    for (int i = 0; i < 4; ++i) {
        r.push_back(i * i);
    }
    print("до reserve(100)   ", r);
    r.reserve(100);
    print("после reserve(100)", r);
    r.reserve(3);
    print("после reserve(3)  ", r);

    std::cout << "\n=== 10. Константный объект ===\n";
    const DynamicArray constant = original;
    std::cout << "sumOf(const&) = " << sumOf(constant) << "\n";
    std::cout << "constant[2] = " << constant[2] << "\n";
    return 0;
}
