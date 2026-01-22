#pragma once
#include <cstdint>

// Minimal deterministic RNG (xorshift64*)
struct Rng {
    uint64_t state;
    Rng(uint64_t seed = 0x1337ULL) : state(seed ? seed : 0x1337ULL) {}
    uint64_t next_u64() {
        uint64_t x = state;
        x ^= x >> 12;
        x ^= x << 25;
        x ^= x >> 27;
        state = x;
        return x * 2685821657736338717ULL;
    }
    // inclusive [0, n-1]
    uint64_t uniform_uint64(uint64_t n) {
        // reject sampling
        if (n == 0) return 0;
        uint64_t threshold = (~uint64_t(0) - (n - 1)) % n;
        while (true) {
            uint64_t r = next_u64();
            if (r >= threshold) return r % n;
        }
    }
    int uniform(int n) { return int(uniform_uint64(uint64_t(n))); }
};
