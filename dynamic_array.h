#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <cstddef>
#include <functional>
#include <optional>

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

class ImmutableArray {
public:
    ImmutableArray();
    explicit ImmutableArray(const DynamicArray& source);
    ImmutableArray(const ImmutableArray& other) noexcept;
    ImmutableArray& operator=(const ImmutableArray& other) noexcept;
    ~ImmutableArray();

    ImmutableArray push_back(int value) const;
    ImmutableArray insert(std::size_t position, int value) const;
    ImmutableArray erase(std::size_t position) const;
    ImmutableArray set(std::size_t index, int value) const;

    std::optional<int> get(std::size_t index) const;

    ImmutableArray map(const std::function<int(int)>& transform) const;
    ImmutableArray filter(const std::function<bool(int)>& predicate) const;
    long long reduce(long long initial, const std::function<long long(long long, int)>& combine) const;

    std::size_t size() const noexcept;
    bool empty() const noexcept;
    std::size_t useCount() const noexcept;
    bool sharesStorageWith(const ImmutableArray& other) const noexcept;

    static std::size_t blockCopies() noexcept;

private:
    struct Block {
        explicit Block(std::size_t capacity) : items(capacity), refs(1) {}

        DynamicArray items;
        std::size_t refs;
    };

    explicit ImmutableArray(std::size_t capacity);

    ImmutableArray copyWithCapacity(std::size_t capacity) const;
    void release() noexcept;

    Block* block_;

    static std::size_t blockCopies_;
};

#endif
