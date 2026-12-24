#include "dynamic_array.h"

#include <chrono>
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

void print(const char* title, const ImmutableArray& array) {
    std::cout << title << ": [";
    for (std::size_t i = 0; i < array.size(); ++i) {
        std::cout << (i > 0 ? ", " : "") << *array.get(i);
    }
    std::cout << "] размер=" << array.size() << " ссылок на блок=" << array.useCount() << "\n";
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

    std::cout << "\n=== 11. Неизменяемый массив: пустой и границы ===\n";
    const ImmutableArray none;
    print("пустой", none);
    std::cout << "get(0).has_value() = " << none.get(0).has_value() << "\n";
    try {
        none.erase(0);
    } catch (const std::out_of_range& e) {
        std::cout << e.what() << "\n";
    }
    const ImmutableArray one = none.push_back(7);
    const ImmutableArray removed = one.erase(0);
    print("один элемент", one);
    print("после удаления", removed);
    try {
        removed.erase(0);
    } catch (const std::out_of_range& e) {
        std::cout << "повторное удаление: " << e.what() << "\n";
    }
    try {
        one.insert(2, 1);
    } catch (const std::out_of_range& e) {
        std::cout << e.what() << "\n";
    }
    try {
        one.set(1, 1);
    } catch (const std::out_of_range& e) {
        std::cout << e.what() << "\n";
    }

    std::cout << "\n=== 12. Прежние версии не меняются ===\n";
    const ImmutableArray base(original);
    const ImmutableArray appended = base.push_back(6);
    const ImmutableArray inserted = base.insert(0, 0);
    const ImmutableArray erased = base.erase(2);
    const ImmutableArray changed = base.set(0, 100);
    print("base     ", base);
    print("push_back", appended);
    print("insert   ", inserted);
    print("erase    ", erased);
    print("set      ", changed);

    std::cout << "\n=== 13. Разделение блока ===\n";
    const std::size_t copiesBefore = ImmutableArray::blockCopies();
    const ImmutableArray first = base;
    const ImmutableArray second = base;
    std::cout << "first и second разделяют блок: " << first.sharesStorageWith(second) << "\n";
    std::cout << "ссылок на блок: " << base.useCount() << "\n";
    std::cout << "скопировано блоков: " << ImmutableArray::blockCopies() - copiesBefore << "\n";
    const ImmutableArray modified = second.set(1, -2);
    std::cout << "после set скопировано блоков: " << ImmutableArray::blockCopies() - copiesBefore << "\n";
    std::cout << "first и modified разделяют блок: " << first.sharesStorageWith(modified) << "\n";
    print("first   ", first);
    print("modified", modified);

    std::cout << "\n=== 14. Преобразование, фильтрация, свёртка ===\n";
    print("квадраты", base.map([](int x) { return x * x; }));
    print("чётные  ", base.filter([](int x) { return x % 2 == 0; }));
    std::cout << "сумма = " << base.reduce(0, [](long long acc, int x) { return acc + x; }) << "\n";
    print("base    ", base);

    std::cout << "\n=== 15. Замер: 1000 добавлений ===\n";
    constexpr int additions = 1000;
    using Clock = std::chrono::steady_clock;
    using Microseconds = std::chrono::duration<double, std::micro>;

    const auto mutableStart = Clock::now();
    DynamicArray mutableArray;
    for (int i = 0; i < additions; ++i) {
        mutableArray.push_back(i);
    }
    const Microseconds mutableTime = Clock::now() - mutableStart;

    const std::size_t copiesStart = ImmutableArray::blockCopies();
    const auto immutableStart = Clock::now();
    ImmutableArray immutableArray;
    for (int i = 0; i < additions; ++i) {
        immutableArray = immutableArray.push_back(i);
    }
    const Microseconds immutableTime = Clock::now() - immutableStart;

    std::cout << "изменяемая:   " << mutableTime.count() << " мкс, размер=" << mutableArray.size() << "\n";
    std::cout << "неизменяемая: " << immutableTime.count() << " мкс, размер=" << immutableArray.size()
              << ", скопировано блоков=" << ImmutableArray::blockCopies() - copiesStart << "\n";
    return 0;
}
