/**
 * Copyright (c) 2026 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */

/**
 * @file ops_impl.h
 * @brief Internal operator implementations (not exposed in public API)
 *
 * This header declares internal operator functions that are used by the
 * public API layer (lib/generator.cpp) but are not exposed to end users.
 */

#pragma once

#include "acl/acl.h"

#ifdef __cplusplus
/**
 * @brief Algorithm identifiers accepted by _aclrandStatelessRandomUniformV2
 *
 * Only Philox (ALG_PHILOX = 1) is implemented. Other alg values are rejected
 * with ACL_ERROR_INVALID_PARAM before the kernel launches instead of silently
 * falling back to the Philox sequence, keeping the internal API consistent
 * with aclrandGenerateUniform() returning ACLRAND_STATUS_TYPE_ERROR for
 * unimplemented rng_type values.
 */
constexpr int32_t ALG_PHILOX = 1;

extern "C" {
#endif

/**
 * @brief Internal stateless random uniform distribution v2
 *
 * Generates uniformly distributed random numbers in range [0, 1)
 * using Philox algorithm. This is an internal function called by
 * aclrandGenerateUniform().
 *
 * @param seed    Random seed for Philox RNG
 * @param offset  Starting offset in random sequence
 * @param alg     Algorithm identifier; only ALG_PHILOX is supported,
 *                other values return ACL_ERROR_INVALID_PARAM
 * @param output  Output array pointer (host memory)
 * @param n       Number of random numbers to generate
 * @param dtype   Data type of output (ACL_FLOAT, ACL_FLOAT16, or ACL_BF16)
 * @param stream  ACL stream for async execution (nullptr for default stream)
 *
 * @return ACL_SUCCESS on success, ACL_ERROR otherwise
 */
aclError _aclrandStatelessRandomUniformV2(
    uint64_t seed, uint64_t offset, int32_t alg, void* output, uint64_t n, aclDataType dtype, aclrtStream stream);

/**
 * @brief Number of Philox counter values consumed by one _aclrandStatelessRandomUniformV2 call
 *
 * Generates no random numbers; only replays the tiling math to report how far the
 * counter advances. A stateful Generator must advance its offset by this amount so
 * that consecutive calls do not re-emit the same sequence. The value can exceed
 * ceil(n / 4) because each per-core tile pads its generation count up to a whole
 * vector repeat before advancing the counter.
 *
 * @param n        Number of random numbers the corresponding generate call produces
 * @param dtype    Data type of that call (ACL_FLOAT, ACL_FLOAT16, or ACL_BF16)
 * @param counters Output: consumed Philox counter count
 *
 * @return ACL_SUCCESS on success, ACL_ERROR_INVALID_PARAM for invalid n/dtype/counters
 */
aclError _aclrandStatelessRandomUniformV2CounterUsage(uint64_t n, aclDataType dtype, uint64_t* counters);

/* Add more internal operator declarations here as needed:
 *
 * aclError _aclrandStatelessRandomNormalV2(...);
 * aclError _aclrandStatelessRandIntV2(...);
 */

#ifdef __cplusplus
}
#endif
