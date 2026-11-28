#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <cstddef>

class DynamicArray {
public:
    explicit DynamicArray(std::size_t initialCapacity = 8);
    DynamicArray(const DynamicArray& other);
    DynamicArray& operator=(const DynamicArray& other);
    ~DynamicArray();

    int& operator[](std::size_t index);
    const int& operator[](std::size_t index) const;

    int& at(std::size_t index);
    const int& at(std::size_t index) const;

    void push_back(int value);
    void insert(std::size_t position, int value);
    void erase(std::size_t position);
    void reserve(std::size_t newCapacity);

    std::size_t size() const noexcept;
    std::size_t capacity() const noexcept;
    bool empty() const noexcept;

private:
    void reallocate(std::size_t newCapacity);

    int* data_;
    std::size_t size_;
    std::size_t capacity_;
};

#endif
