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

std::size_t ImmutableArray::blockCopies_ = 0;

ImmutableArray::ImmutableArray()
    : block_(new Block(0)) {
}

ImmutableArray::ImmutableArray(std::size_t capacity)
    : block_(new Block(capacity)) {
}

ImmutableArray::ImmutableArray(const DynamicArray& source)
    : block_(new Block(source.size())) {
    for (std::size_t i = 0; i < source.size(); ++i) {
        block_->items.push_back(source[i]);
    }
}

ImmutableArray::ImmutableArray(const ImmutableArray& other) noexcept
    : block_(other.block_) {
    ++block_->refs;
}

ImmutableArray& ImmutableArray::operator=(const ImmutableArray& other) noexcept {
    ++other.block_->refs;
    release();
    block_ = other.block_;
    return *this;
}

ImmutableArray::~ImmutableArray() {
    release();
}

ImmutableArray ImmutableArray::push_back(int value) const {
    ImmutableArray result = copyWithCapacity(size() + 1);
    result.block_->items.push_back(value);
    return result;
}

ImmutableArray ImmutableArray::insert(std::size_t position, int value) const {
    if (position > size()) {
        throw std::out_of_range("ImmutableArray::insert: позиция за границами массива");
    }
    ImmutableArray result = copyWithCapacity(size() + 1);
    result.block_->items.insert(position, value);
    return result;
}

ImmutableArray ImmutableArray::erase(std::size_t position) const {
    if (position >= size()) {
        throw std::out_of_range("ImmutableArray::erase: позиция за границами массива");
    }
    ImmutableArray result = copyWithCapacity(size());
    result.block_->items.erase(position);
    return result;
}

ImmutableArray ImmutableArray::set(std::size_t index, int value) const {
    if (index >= size()) {
        throw std::out_of_range("ImmutableArray::set: индекс за границами массива");
    }
    if (block_->items[index] == value) {
        return *this;
    }
    ImmutableArray result = copyWithCapacity(size());
    result.block_->items[index] = value;
    return result;
}

std::optional<int> ImmutableArray::get(std::size_t index) const {
    if (index >= size()) {
        return std::nullopt;
    }
    return block_->items[index];
}

ImmutableArray ImmutableArray::map(const std::function<int(int)>& transform) const {
    if (empty()) {
        return *this;
    }
    ImmutableArray result = copyWithCapacity(size());
    for (std::size_t i = 0; i < result.size(); ++i) {
        result.block_->items[i] = transform(result.block_->items[i]);
    }
    return result;
}

ImmutableArray ImmutableArray::filter(const std::function<bool(int)>& predicate) const {
    ImmutableArray result(size());
    for (std::size_t i = 0; i < size(); ++i) {
        const int value = block_->items[i];
        if (predicate(value)) {
            result.block_->items.push_back(value);
        }
    }
    if (result.size() == size()) {
        return *this;
    }
    ++blockCopies_;
    return result;
}

long long ImmutableArray::reduce(long long initial,
                                 const std::function<long long(long long, int)>& combine) const {
    long long result = initial;
    for (std::size_t i = 0; i < size(); ++i) {
        result = combine(result, block_->items[i]);
    }
    return result;
}

std::size_t ImmutableArray::size() const noexcept {
    return block_->items.size();
}

bool ImmutableArray::empty() const noexcept {
    return block_->items.empty();
}

std::size_t ImmutableArray::useCount() const noexcept {
    return block_->refs;
}

bool ImmutableArray::sharesStorageWith(const ImmutableArray& other) const noexcept {
    return block_ == other.block_;
}

std::size_t ImmutableArray::blockCopies() noexcept {
    return blockCopies_;
}

ImmutableArray ImmutableArray::copyWithCapacity(std::size_t capacity) const {
    ImmutableArray result(capacity);
    for (std::size_t i = 0; i < size(); ++i) {
        result.block_->items.push_back(block_->items[i]);
    }
    ++blockCopies_;
    return result;
}

void ImmutableArray::release() noexcept {
    if (--block_->refs == 0) {
        delete block_;
    }
}
