/**
 * Copyright (c) 2026 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */

#include "internal/xorwow.h"

#include <algorithm>
#include <memory>
#include <new>

namespace opsrand {
namespace xorwow {
namespace {

constexpr unsigned WORD_BITS = 32;
constexpr unsigned STREAM_SPACING_LOG2 = 67;
constexpr unsigned JUMP_BITS = STREAM_SPACING_LOG2 + STREAM_BITS;
constexpr size_t MAX_OUTPUT_ELEMENTS = 1ULL << 30;

State initialState(uint64_t seed)
{
    // Seed-to-state mapping for cuRAND XORWOW compatibility, with modulo 2^32 arithmetic.
    const uint32_t a = (static_cast<uint32_t>(seed) ^ 0xaad26b49U) * 1099087573U;
    const uint32_t b = (static_cast<uint32_t>(seed >> WORD_BITS) ^ 0xf7dcefddU) * 2591861531U;
    return {{{123456789U + a, 362436069U ^ a, 521288629U + b, 88675123U ^ b, 5783321U + a}},
            6615241U + a + b};
}

// A column is the image of a single input bit under a linear transition.
struct Transition {
    Vector columns[WORDS * WORD_BITS];

    Vector apply(const Vector& input) const
    {
        Vector result{};
        for (unsigned word = 0; word < WORDS; ++word) {
            for (uint32_t bits = input.v[word]; bits != 0; bits &= bits - 1) {
                const Vector& column = columns[word * WORD_BITS + __builtin_ctz(bits)];
                for (unsigned i = 0; i < WORDS; ++i) {
                    result.v[i] ^= column.v[i];
                }
            }
        }
        return result;
    }
};

// Construct T^(2^k) once. This handles large offsets in logarithmic time and
// avoids carrying a dependency on vendor-generated jump tables.
struct JumpTable {
    Transition power[JUMP_BITS];

    JumpTable()
    {
        for (unsigned bit = 0; bit < WORDS * WORD_BITS; ++bit) {
            Vector basis{};
            basis.v[bit / WORD_BITS] = 1U << (bit % WORD_BITS);
            step(basis);
            power[0].columns[bit] = basis;
        }
        for (unsigned k = 1; k < JUMP_BITS; ++k) {
            const Transition& previous = power[k - 1];
            for (unsigned bit = 0; bit < WORDS * WORD_BITS; ++bit) {
                power[k].columns[bit] = previous.apply(previous.columns[bit]);
            }
        }
    }

    void skip(Vector& x, uint64_t steps, unsigned startBit) const
    {
        while (steps != 0) {
            x = power[startBit + __builtin_ctzll(steps)].apply(x);
            steps &= steps - 1;
        }
    }
};

void prepareStates(State* states, uint32_t lanes, uint64_t seed, uint64_t offset, uint64_t consumed)
{
    // cuRAND interleaves 4096 streams spaced 2^67 steps apart. Each stream's
    // starting position wraps at 64 bits, but later rows advance its own state.
    static const JumpTable jumps;
    const State base = initialState(seed);
    State current;
    for (uint32_t i = 0; i < lanes; ++i) {
        const uint64_t index = consumed + i;
        const uint32_t slot = index % STREAMS;
        const uint64_t start = offset + slot;
        const uint32_t lane = start % STREAMS;
        if (i == 0 || lane == 0 || slot == 0) {
            const uint64_t row = start / STREAMS + index / STREAMS;
            current = base;
            jumps.skip(current.x, row, 0);
            jumps.skip(current.x, lane, STREAM_SPACING_LOG2);
            current.weyl += static_cast<uint32_t>(row) * WEYL_STEP;
        } else {
            // Consecutive lanes on one row differ by a single stream jump.
            current.x = jumps.power[STREAM_SPACING_LOG2].apply(current.x);
        }
        states[i] = current;
    }
}
} // namespace

aclError generate(uint64_t seed, uint64_t offset, uint64_t consumed, float* output, size_t n, bool host,
                  aclrtStream stream)
{
    if (n == 0 || n > MAX_OUTPUT_ELEMENTS || output == nullptr) {
        return ACL_ERROR_RT_PARAM_INVALID;
    }
    const uint32_t lanes = std::min<size_t>(n, STREAMS);
    std::unique_ptr<State[]> states(new (std::nothrow) State[lanes]);
    if (!states) {
        return ACL_ERROR_RT_MEMORY_ALLOCATION;
    }
    prepareStates(states.get(), lanes, seed, offset, consumed);
    if (!host) {
        return generateDevice(states.get(), lanes, output, static_cast<uint32_t>(n), stream);
    }
    for (size_t i = 0; i < n; ++i) {
        output[i] = nextUniform(states[i % STREAMS]);
    }
    return ACL_SUCCESS;
}

} // namespace xorwow
} // namespace opsrand
