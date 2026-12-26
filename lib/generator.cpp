/**
 * Copyright (c) 2026 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */

#include "generator.h"

#include <array>
#include <new>

#include "cann_ops_rand.h"
#include "internal/ops_impl.h"
#include "internal/xorwow.h"

namespace {

/**
 * @brief Convert aclError to aclrandStatus_t
 *
 * Maps ACL runtime error codes to ops-rand library error codes.
 *
 * Error code ranges in ACL:
 *   - 107xxx: Parameter/invalid state errors
 *   - 207xxx: Resource allocation/feature support errors
 *   - 507xxx: Internal/runtime errors
 *
 * @param aclRet ACL runtime error code
 * @return Corresponding aclrandStatus_t error code
 */
aclrandStatus_t toAclrandStatus(aclError aclRet) {
    if (aclRet == ACL_SUCCESS) {
        return ACLRAND_STATUS_SUCCESS;
    }

    // Parameter errors (107xxx): 107000-107039
    // Next range starts at 207000 (ACL_ERROR_RT_FEATURE_NOT_SUPPORT)
    if (aclRet >= ACL_ERROR_RT_PARAM_INVALID && aclRet < ACL_ERROR_RT_FEATURE_NOT_SUPPORT) {
        return ACLRAND_STATUS_OUT_OF_RANGE;
    }

    // Resource/feature errors (207xxx)
    switch (aclRet) {
        case ACL_ERROR_RT_MEMORY_ALLOCATION:
        case ACL_ERROR_RT_RESOURCE_ALLOC_FAIL:
            return ACLRAND_STATUS_ALLOCATION_FAILED;
        case ACL_ERROR_RT_FEATURE_NOT_SUPPORT:
            return ACLRAND_STATUS_TYPE_ERROR;
        default:
            break;
    }

    // Internal/runtime errors (507xxx)
    switch (aclRet) {
        case ACL_ERROR_RT_MODEL_EXECUTE:
        case ACL_ERROR_RT_AICORE_TIMEOUT:
        case ACL_ERROR_RT_AICORE_EXCEPTION:
        case ACL_ERROR_RT_STREAM_TASK_FULL:
            return ACLRAND_STATUS_LAUNCH_FAILURE;
        default:
            break;
    }

    // Other unknown errors
    return ACLRAND_STATUS_INTERNAL_ERROR;
}

bool isKnownRngType(aclrandRngType_t type)
{
    switch (type) {
        case ACLRAND_RNG_TEST:
        case ACLRAND_RNG_PSEUDO_DEFAULT:
        case ACLRAND_RNG_PSEUDO_XORWOW:
        case ACLRAND_RNG_PSEUDO_MRG32K3A:
        case ACLRAND_RNG_PSEUDO_MTGP32:
        case ACLRAND_RNG_PSEUDO_PHILOX4_32_10:
        case ACLRAND_RNG_PSEUDO_MT19937:
        case ACLRAND_RNG_QUASI_DEFAULT:
        case ACLRAND_RNG_QUASI_SOBOL32:
        case ACLRAND_RNG_QUASI_SCRAMBLED_SOBOL32:
        case ACLRAND_RNG_QUASI_SOBOL64:
        case ACLRAND_RNG_QUASI_SCRAMBLED_SOBOL64:
            return true;
        default:
            return false;
    }
}

aclrandStatus_t createGenerator(aclrandGenerator_t* generator, aclrandRngType_t type, bool host)
{
    if (generator == nullptr) {
        return ACLRAND_STATUS_NOT_INITIALIZED;
    }
    if (!isKnownRngType(type)) {
        return ACLRAND_STATUS_TYPE_ERROR;
    }
    auto* g = new (std::nothrow) opsrand::Generator{};
    if (g == nullptr) {
        return ACLRAND_STATUS_ALLOCATION_FAILED;
    }
    g->rng_type = type == ACLRAND_RNG_PSEUDO_DEFAULT ? ACLRAND_RNG_PSEUDO_XORWOW : type;
    g->host = host;
    *generator = reinterpret_cast<aclrandGenerator_t>(g);
    return ACLRAND_STATUS_SUCCESS;
}

void advanceOffset(opsrand::Generator& generator, uint64_t count)
{
    generator.offsetLow += count;
    if (generator.offsetLow < count) {
        ++generator.offsetHigh;
    }
}

// Philox4x32-10: four words per block, interleaved across 2^16 Host sequences.
std::array<uint32_t, 4> hostPhiloxBlock(const opsrand::Generator& g)
{
    constexpr uint64_t multiplier0 = 0xD2511F53ULL;
    constexpr uint64_t multiplier1 = 0xCD9E8D57ULL;
    constexpr uint32_t keyStep0 = 0x9E3779B9U;
    constexpr uint32_t keyStep1 = 0xBB67AE85U;
    constexpr unsigned blockShift = 2 + 16;
    const uint64_t block = (g.offsetHigh << (64 - blockShift)) | (g.offsetLow >> blockShift);
    const uint32_t sequence = (g.offsetLow >> 2) & 0xffffU;
    std::array<uint32_t, 4> words = {
        static_cast<uint32_t>(block), static_cast<uint32_t>(block >> 32), sequence, 0U};
    uint32_t key0 = static_cast<uint32_t>(g.seed);
    uint32_t key1 = static_cast<uint32_t>(g.seed >> 32);
    for (int round = 0; round < 10; ++round) {
        const uint64_t p0 = multiplier0 * words[0];
        const uint64_t p1 = multiplier1 * words[2];
        words = {static_cast<uint32_t>(p1 >> 32) ^ words[1] ^ key0, static_cast<uint32_t>(p1),
                 static_cast<uint32_t>(p0 >> 32) ^ words[3] ^ key1, static_cast<uint32_t>(p0)};
        key0 += keyStep0;
        key1 += keyStep1;
    }
    return words;
}

void generateHostUniform(opsrand::Generator& g, float* output, size_t n)
{
    constexpr float scale = 1.0f / 4294967296.0f;
    size_t written = 0;
    while (written < n) {
        const auto words = hostPhiloxBlock(g);
        const size_t start = g.offsetLow % words.size();
        size_t lane = start;
        for (; lane < words.size() && written < n; ++lane) {
            output[written++] = (static_cast<float>(words[lane]) + 0.5f) * scale;
        }
        advanceOffset(g, lane - start);
    }
}

} // namespace

extern "C" {
aclrandStatus_t aclrandCreateGenerator(aclrandGenerator_t* generator, aclrandRngType_t rng_type)
{
    return createGenerator(generator, rng_type, false);
}

aclrandStatus_t aclrandCreateGeneratorHost(aclrandGenerator_t* generator, aclrandRngType_t rng_type)
{
    return createGenerator(generator, rng_type, true);
}

aclrandStatus_t aclrandSetGeneratorSeed(aclrandGenerator_t generator, uint64_t seed) {
    if (generator == nullptr) {
        return ACLRAND_STATUS_NOT_INITIALIZED;
    }
    opsrand::Generator *g = reinterpret_cast<opsrand::Generator*>(generator);
    g->seed = seed;
    return ACLRAND_STATUS_SUCCESS;
}

aclrandStatus_t aclrandSetGeneratorOffset(aclrandGenerator_t generator, size_t offset) {
    if (generator == nullptr) {
        return ACLRAND_STATUS_NOT_INITIALIZED;
    }
    opsrand::Generator *g = reinterpret_cast<opsrand::Generator*>(generator);
    g->offsetLow = offset;
    g->offsetHigh = 0;
    g->xorwowConsumed = 0;
    return ACLRAND_STATUS_SUCCESS;
}

aclrandStatus_t aclrandSetGeneratorStream(aclrandGenerator_t generator, aclrtStream stream_id) {
    if (generator == nullptr) {
        return ACLRAND_STATUS_NOT_INITIALIZED;
    }
    opsrand::Generator *g = reinterpret_cast<opsrand::Generator*>(generator);
    g->stream_id = stream_id;
    return ACLRAND_STATUS_SUCCESS;
}

aclrandStatus_t aclrandDestroyGenerator(aclrandGenerator_t generator) {
    if (generator == nullptr) {
        return ACLRAND_STATUS_NOT_INITIALIZED;
    }
    opsrand::Generator *g = reinterpret_cast<opsrand::Generator*>(generator);
    delete g;
    return ACLRAND_STATUS_SUCCESS;
}

aclrandStatus_t aclrandGenerateUniform(aclrandGenerator_t generator, float *output, size_t n) {
    if (generator == nullptr) {
        return ACLRAND_STATUS_NOT_INITIALIZED;
    }
    if (output == nullptr || n == 0) {
        return ACLRAND_STATUS_INTERNAL_ERROR;
    }

    opsrand::Generator *g = reinterpret_cast<opsrand::Generator*>(generator);

    aclError ret;
    switch (g->rng_type) {
        case ACLRAND_RNG_PSEUDO_XORWOW:
            ret = opsrand::xorwow::generate(g->seed, g->offsetLow, g->xorwowConsumed, output, n,
                                            g->host, g->stream_id);
            if (ret == ACL_SUCCESS) {
                g->xorwowConsumed += n;
            }
            return toAclrandStatus(ret);
        case ACLRAND_RNG_PSEUDO_PHILOX4_32_10:
            if (g->host) {
                constexpr size_t maxElements = 1ULL << 30;
                if (n > maxElements || n > SIZE_MAX / sizeof(float)) {
                    return ACLRAND_STATUS_OUT_OF_RANGE;
                }
                generateHostUniform(*g, output, n);
                return ACLRAND_STATUS_SUCCESS;
            }
            ret = opsrand::GenerateUniformWithCounter(
                g->seed, g->offsetLow, g->offsetHigh, ALG_PHILOX, output, n, ACL_FLOAT, g->stream_id);
            break;
        default:
            return ACLRAND_STATUS_TYPE_ERROR;
    }

    if (ret != ACL_SUCCESS) {
        return toAclrandStatus(ret);
    }

    // Generator 是有状态随机流: 成功生成后必须把 offset 推进本次消耗的 Philox 计数器数,
    // 否则下一次同长度调用会从同一位置重放同一段序列。推进量由算子侧按自身 tiling 给出
    // (不是 ceil(n / 4) —— 每核尾 tile 的生成数量会补齐到整个向量 repeat 后才推进计数器)。
    uint64_t consumed = 0;
    aclError usageRet = _aclrandStatelessRandomUniformV2CounterUsage(n, ACL_FLOAT, &consumed);
    if (usageRet != ACL_SUCCESS) {
        return toAclrandStatus(usageRet);
    }
    advanceOffset(*g, consumed);

    return ACLRAND_STATUS_SUCCESS;
}

aclrandStatus_t aclrandGetProperty(aclrandLibraryPropertyType_t type, int* value)
{
    int component;
    switch (type) {
        case ACLRAND_MAJOR_VERSION:
            component = ACLRAND_VERSION_MAJOR;
            break;
        case ACLRAND_MINOR_VERSION:
            component = ACLRAND_VERSION_MINOR;
            break;
        case ACLRAND_PATCH_LEVEL:
            component = ACLRAND_VERSION_PATCH;
            break;
        default:
            return ACLRAND_STATUS_OUT_OF_RANGE;
    }
    if (value == nullptr) {
        return ACLRAND_STATUS_INTERNAL_ERROR;
    }
    *value = component;
    return ACLRAND_STATUS_SUCCESS;
}

aclrandStatus_t aclrandGetVersion(int* version)
{
    if (version == nullptr) {
        return ACLRAND_STATUS_INTERNAL_ERROR;
    }
    *version = ACLRAND_VERSION;
    return ACLRAND_STATUS_SUCCESS;
}

} // extern "C"
