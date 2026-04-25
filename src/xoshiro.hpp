//
// Written in 2019 by David Blackman and Sebastiano Vigna (vigna@acm.org)
// Public domain dedication: http://creativecommons.org/publicdomain/zero/1.0/
// Wrapped as a C++ random engine.
//
#pragma once

#include <cstdint>
#include <cstring>
#include <iostream>

namespace Xoshiro {

static inline std::uint64_t rotl64(std::uint64_t x, int k) { return (x << k) | (x >> (64 - k)); }
static inline std::uint32_t rotl32(std::uint32_t x, int k) { return (x << k) | (x >> (32 - k)); }

static inline std::uint32_t extract32From64Left(std::uint64_t x) {
    std::uint32_t out;
    std::memcpy(&out, reinterpret_cast<const std::uint32_t*>(&x), sizeof(std::uint32_t));
    return out;
}

static inline std::uint32_t extract32From64Right(std::uint64_t x) {
    std::uint32_t out;
    std::memcpy(&out, reinterpret_cast<const std::uint32_t*>(&x) + 1, sizeof(std::uint32_t));
    return out;
}

static inline std::uint64_t splitmix64(std::uint64_t seed) {
    std::uint64_t z = (seed + 0x9e3779b97f4a7c15);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9;
    z = (z ^ (z >> 27)) * 0x94d049bb133111eb;
    return z ^ (z >> 31);
}

constexpr static const std::uint64_t JUMP_X256PP[] = {0x180ec6d33cfd0aba, 0xd5a61266f0c9392c,
                                                      0xa9582618e03fc9aa, 0x39abdc4529b1661c};

template <class IntT, class RngT>
static inline void jumpState(const IntT jumpTable[4], RngT& rng) {
    IntT s0 = 0, s1 = 0, s2 = 0, s3 = 0;
    for (int i = 0; i < 4; i++) {
        for (int b = 0; b < 8 * static_cast<int>(sizeof(IntT)); b++) {
            if (jumpTable[i] & (static_cast<IntT>(1) << b)) {
                s0 ^= rng.state[0];
                s1 ^= rng.state[1];
                s2 ^= rng.state[2];
                s3 ^= rng.state[3];
            }
            rng();
        }
    }
    rng.state[0] = s0;
    rng.state[1] = s1;
    rng.state[2] = s2;
    rng.state[3] = s3;
}

class Xoshiro256PP {
public:
    using result_type = std::uint64_t;
    std::uint64_t state[4] = {0x3d23dce41c588f8c, 0x10c770bb8da027b0, 0xc7a4c5e87c63ba25,
                              0xa830f83239465a2e};

    constexpr static result_type min() { return 0; }
    constexpr static result_type max() { return UINT64_MAX; }

    Xoshiro256PP() = default;

    explicit Xoshiro256PP(std::uint64_t seed) { this->seed(seed); }
    explicit Xoshiro256PP(const std::uint64_t s[4]) { std::memcpy(state, s, 4 * sizeof(std::uint64_t)); }

    void seed(std::uint64_t s) {
        state[0] = splitmix64(splitmix64(s));
        state[1] = splitmix64(state[0]);
        state[2] = splitmix64(state[1]);
        state[3] = splitmix64(state[2]);
    }

    result_type operator()() {
        const std::uint64_t result = rotl64(state[0] + state[3], 23) + state[0];
        const std::uint64_t t = state[1] << 17;
        state[2] ^= state[0];
        state[3] ^= state[1];
        state[1] ^= state[2];
        state[0] ^= state[3];
        state[2] ^= t;
        state[3] = rotl64(state[3], 45);
        return result;
    }

    Xoshiro256PP jump() {
        Xoshiro256PP newGen = *this;
        jumpState(JUMP_X256PP, newGen);
        return newGen;
    }
};

} // namespace Xoshiro
