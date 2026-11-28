#include "dynamic_array.h"

#include <algorithm>
#include <stdexcept>

DynamicArray::DynamicArray(std::size_t initialCapacity)
    : data_(initialCapacity > 0 ? new int[initialCapacity] : nullptr),
      size_(0),
      capacity_(initialCapacity) {
}

DynamicArray::DynamicArray(const DynamicArray& other)
    : data_(other.capacity_ > 0 ? new int[other.capacity_] : nullptr),
      size_(other.size_),
      capacity_(other.capacity_) {
    std::copy(other.data_, other.data_ + other.size_, data_);
}

DynamicArray& DynamicArray::operator=(const DynamicArray& other) {
    if (this == &other) {
        return *this;
    }
    int* block = other.capacity_ > 0 ? new int[other.capacity_] : nullptr;
    std::copy(other.data_, other.data_ + other.size_, block);
    delete[] data_;
    data_ = block;
    size_ = other.size_;
    capacity_ = other.capacity_;
    return *this;
}

DynamicArray::~DynamicArray() {
    delete[] data_;
}

int& DynamicArray::operator[](std::size_t index) {
    return data_[index];
}

const int& DynamicArray::operator[](std::size_t index) const {
    return data_[index];
}

int& DynamicArray::at(std::size_t index) {
    if (index >= size_) {
        throw std::out_of_range("DynamicArray::at: индекс за границами массива");
    }
    return data_[index];
}

const int& DynamicArray::at(std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("DynamicArray::at: индекс за границами массива");
    }
    return data_[index];
}

void DynamicArray::push_back(int value) {
    if (size_ == capacity_) {
        reallocate(capacity_ == 0 ? 1 : capacity_ * 2);
    }
    data_[size_] = value;
    ++size_;
}

void DynamicArray::insert(std::size_t position, int value) {
    if (position > size_) {
        throw std::out_of_range("DynamicArray::insert: позиция за границами массива");
    }
    if (size_ == capacity_) {
        reallocate(capacity_ == 0 ? 1 : capacity_ * 2);
    }
    std::copy_backward(data_ + position, data_ + size_, data_ + size_ + 1);
    data_[position] = value;
    ++size_;
}

void DynamicArray::erase(std::size_t position) {
    if (position >= size_) {
        throw std::out_of_range("DynamicArray::erase: позиция за границами массива");
    }
    std::copy(data_ + position + 1, data_ + size_, data_ + position);
    --size_;
}

void DynamicArray::reserve(std::size_t newCapacity) {
    if (newCapacity > capacity_) {
        reallocate(newCapacity);
    }
}

std::size_t DynamicArray::size() const noexcept {
    return size_;
}

std::size_t DynamicArray::capacity() const noexcept {
    return capacity_;
}

bool DynamicArray::empty() const noexcept {
    return size_ == 0;
}

void DynamicArray::reallocate(std::size_t newCapacity) {
    int* block = newCapacity > 0 ? new int[newCapacity] : nullptr;
    std::copy(data_, data_ + size_, block);
    delete[] data_;
    data_ = block;
    capacity_ = newCapacity;
}
