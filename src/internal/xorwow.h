/**
 * Copyright (c) 2026 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */

#pragma once

#include <stdint.h>
#include "acl/acl.h"

namespace opsrand {
namespace xorwow {

constexpr uint32_t STREAM_BITS = 12;
constexpr uint32_t STREAMS = 1U << STREAM_BITS;
constexpr uint32_t WEYL_STEP = 362437U;
constexpr uint32_t WORDS = 5;

struct Vector {
    uint32_t v[WORDS];
};

struct State {
    Vector x;
    uint32_t weyl;
};

// Marsaglia's XORWOW. Keep the linear transition separate from the Weyl counter
// so the same recurrence can be used to construct the skip-ahead table.
#ifdef __CCE_AICORE__
__simt_callee__
#endif
static inline void step(Vector& x)
{
    const uint32_t t = x.v[0] ^ (x.v[0] >> 2);
    x.v[0] = x.v[1];
    x.v[1] = x.v[2];
    x.v[2] = x.v[3];
    x.v[3] = x.v[4];
    x.v[4] ^= (x.v[4] << 4) ^ t ^ (t << 1);
}

#ifdef __CCE_AICORE__
__simt_callee__
#endif
static inline float nextUniform(State& state)
{
    step(state.x);
    state.weyl += WEYL_STEP;
    const uint32_t bits = state.x.v[4] + state.weyl;
    constexpr float scale = 1.0f / 4294967296.0f;
    return (static_cast<float>(bits) + 0.5f) * scale;
}

// On failure the kernel may still be using the buffer. Keep the first error
// and never fall back to an immediate free if synchronized release also fails.
template <typename ReleaseWithSync>
inline aclError checkDeviceSync(aclError status, void* buffer, ReleaseWithSync releaseWithSync)
{
    if (status != ACL_SUCCESS) {
        (void)releaseWithSync(buffer);
    }
    return status;
}

aclError generate(uint64_t seed, uint64_t offset, uint64_t consumed, float* output, size_t n, bool host,
                  aclrtStream stream);
aclError generateDevice(const State* states, uint32_t lanes, float* output, uint32_t n, aclrtStream stream);

} // namespace xorwow
} // namespace opsrand
