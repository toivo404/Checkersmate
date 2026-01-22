#pragma once
#include <cstddef>
#include <stdexcept>

// Simple fixed-capacity vector with trivial POD semantics
template<typename T, size_t Capacity>
struct StaticVector {
    T data[Capacity];
    size_t size = 0;

    void push_back(const T& v) {
        if (size >= Capacity) throw std::runtime_error("StaticVector overflow");
        data[size++] = v;
    }
    T& operator[](size_t i) { return data[i]; }
    const T& operator[](size_t i) const { return data[i]; }
    void clear() { size = 0; }
};
