/**
 * Copyright (c) 2026 Huawei Technologies Co., Ltd.
 * This program is free software; you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */

/**
 * @file generator_test.cpp
 * @brief Generator API unit tests
 */

#include "generator_test.h"
#include "cann_ops_rand.h"
#include "internal/xorwow.h"
#include <iostream>
#include <limits>
#include <type_traits>

namespace GeneratorTest {

// Test create generator
void test_create_generator(aclrtStream stream, OpsRandTest::TestStats& stats)
{
    TEST_CASE_BEGIN("test_create_generator");

    aclrandGenerator_t generator;
    aclrandStatus_t ret = aclrandCreateGenerator(&generator, ACLRAND_RNG_PSEUDO_DEFAULT);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandCreateGenerator failed");
    TEST_ASSERT(stats, generator != nullptr, "generator should not be null");

    ret = aclrandDestroyGenerator(generator);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandDestroyGenerator failed");

    TEST_CASE_PASS(stats, "test_create_generator");
}

// Test create with null pointer
void test_create_null_generator(aclrtStream stream, OpsRandTest::TestStats& stats)
{
    TEST_CASE_BEGIN("test_create_null_generator");

    aclrandStatus_t ret = aclrandCreateGenerator(nullptr, ACLRAND_RNG_PSEUDO_DEFAULT);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_NOT_INITIALIZED, "aclrandCreateGenerator with null should fail");

    TEST_CASE_PASS(stats, "test_create_null_generator");
}

// Test set seed
void test_set_seed(aclrtStream stream, OpsRandTest::TestStats& stats)
{
    TEST_CASE_BEGIN("test_set_seed");

    aclrandGenerator_t generator;
    aclrandStatus_t ret = aclrandCreateGenerator(&generator, ACLRAND_RNG_PSEUDO_DEFAULT);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandCreateGenerator failed");

    ret = aclrandSetGeneratorSeed(generator, 12345);  // 12345为测试用的固定seed
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandSetGeneratorSeed failed");

    ret = aclrandSetGeneratorSeed(nullptr, 12345);  // 12345为测试用的固定seed
    TEST_ASSERT(stats, ret != ACLRAND_STATUS_SUCCESS, "aclrandSetGeneratorSeed with null should fail");

    ret = aclrandDestroyGenerator(generator);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandDestroyGenerator failed");

    TEST_CASE_PASS(stats, "test_set_seed");
}

// Test set offset
void test_set_offset(aclrtStream stream, OpsRandTest::TestStats& stats)
{
    TEST_CASE_BEGIN("test_set_offset");

    aclrandGenerator_t generator;
    aclrandStatus_t ret = aclrandCreateGenerator(&generator, ACLRAND_RNG_PSEUDO_DEFAULT);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandCreateGenerator failed");

    ret = aclrandSetGeneratorOffset(generator, 100);  // 100为测试用的固定offset
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandSetGeneratorOffset failed");

    ret = aclrandSetGeneratorOffset(nullptr, 100);  // 100为测试用的固定offset
    TEST_ASSERT(stats, ret != ACLRAND_STATUS_SUCCESS, "aclrandSetGeneratorOffset with null should fail");

    ret = aclrandDestroyGenerator(generator);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandDestroyGenerator failed");

    TEST_CASE_PASS(stats, "test_set_offset");
}

// Test set stream
void test_set_stream(aclrtStream stream, OpsRandTest::TestStats& stats)
{
    TEST_CASE_BEGIN("test_set_stream");

    aclrandGenerator_t generator;
    aclrandStatus_t ret = aclrandCreateGenerator(&generator, ACLRAND_RNG_PSEUDO_DEFAULT);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandCreateGenerator failed");

    ret = aclrandSetGeneratorStream(generator, stream);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandSetGeneratorStream failed");

    ret = aclrandSetGeneratorStream(nullptr, stream);
    TEST_ASSERT(stats, ret != ACLRAND_STATUS_SUCCESS, "aclrandSetGeneratorStream with null generator should fail");

    ret = aclrandDestroyGenerator(generator);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandDestroyGenerator failed");

    TEST_CASE_PASS(stats, "test_set_stream");
}

// Test destroy null generator
void test_destroy_null_generator(aclrtStream stream, OpsRandTest::TestStats& stats)
{
    TEST_CASE_BEGIN("test_destroy_null_generator");

    aclrandStatus_t ret = aclrandDestroyGenerator(nullptr);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_NOT_INITIALIZED, "aclrandDestroyGenerator with null should fail");

    TEST_CASE_PASS(stats, "test_destroy_null_generator");
}

// Test aclrandGenerateUniform basic functionality
void test_generate_uniform(aclrtStream stream, OpsRandTest::TestStats& stats)
{
    TEST_CASE_BEGIN("test_generate_uniform");

    // Create generator
    aclrandGenerator_t generator;
    aclrandStatus_t ret = aclrandCreateGenerator(&generator, ACLRAND_RNG_PSEUDO_DEFAULT);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandCreateGenerator failed");

    // Set parameters
    ret = aclrandSetGeneratorSeed(generator, 12345);  // 12345为测试用的固定seed
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandSetGeneratorSeed failed");

    ret = aclrandSetGeneratorOffset(generator, 0);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandSetGeneratorOffset failed");

    // Generate random numbers
    const uint64_t n = 100;
    float output[n];
    aclrandStatus_t status = aclrandGenerateUniform(generator, output, n);
    TEST_ASSERT(stats, status == ACLRAND_STATUS_SUCCESS, "aclrandGenerateUniform failed");

    // XORWOW produces values in (0, 1]
    bool all_in_range = true;
    for (uint64_t i = 0; i < n; ++i) {
        if (!(output[i] > 0.0f && output[i] <= 1.0f)) {
            all_in_range = false;
            break;
        }
    }
    TEST_ASSERT(stats, all_in_range, "values not in (0, 1]");

    ret = aclrandDestroyGenerator(generator);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandDestroyGenerator failed");

    TEST_CASE_PASS(stats, "test_generate_uniform");
}

// Test aclrandGenerateUniform with null parameters
void test_generate_uniform_null(aclrtStream stream, OpsRandTest::TestStats& stats)
{
    TEST_CASE_BEGIN("test_generate_uniform_null");

    aclrandGenerator_t generator;
    aclrandStatus_t ret = aclrandCreateGenerator(&generator, ACLRAND_RNG_PSEUDO_DEFAULT);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandCreateGenerator failed");

    float output[10];

    // Null generator pointer
    aclrandStatus_t status = aclrandGenerateUniform(nullptr, output, 10);
    TEST_ASSERT(stats, status == ACLRAND_STATUS_NOT_INITIALIZED,
                "null generator should return NOT_INITIALIZED");

    // Null output
    status = aclrandGenerateUniform(generator, nullptr, 10);  // 10为要生成的随机数个数
    TEST_ASSERT(stats, status != ACLRAND_STATUS_SUCCESS, "aclrandGenerateUniform with null output should fail");

    // Zero size
    status = aclrandGenerateUniform(generator, output, 0);
    TEST_ASSERT(stats, status != ACLRAND_STATUS_SUCCESS, "aclrandGenerateUniform with zero n should fail");

    ret = aclrandDestroyGenerator(generator);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandDestroyGenerator failed");

    TEST_CASE_PASS(stats, "test_generate_uniform_null");
}

// Test aclrandGenerateUniform reproducibility
void test_generate_uniform_reproducibility(aclrtStream stream, OpsRandTest::TestStats& stats)
{
    TEST_CASE_BEGIN("test_generate_uniform_reproducibility");

    const uint64_t n = 50;
    float output1[n];
    float output2[n];

    // First generation
    aclrandGenerator_t gen1;
    aclrandStatus_t ret = aclrandCreateGenerator(&gen1, ACLRAND_RNG_PSEUDO_DEFAULT);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandCreateGenerator failed");
    ret = aclrandSetGeneratorSeed(gen1, 99999);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandSetGeneratorSeed failed");
    ret = aclrandSetGeneratorOffset(gen1, 0);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandSetGeneratorOffset failed");
    aclrandStatus_t status = aclrandGenerateUniform(gen1, output1, n);
    TEST_ASSERT(stats, status == ACLRAND_STATUS_SUCCESS, "aclrandGenerateUniform failed");
    ret = aclrandDestroyGenerator(gen1);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandDestroyGenerator failed");

    // Second generation (same parameters)
    aclrandGenerator_t gen2;
    ret = aclrandCreateGenerator(&gen2, ACLRAND_RNG_PSEUDO_DEFAULT);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandCreateGenerator failed");
    ret = aclrandSetGeneratorSeed(gen2, 99999);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandSetGeneratorSeed failed");
    ret = aclrandSetGeneratorOffset(gen2, 0);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandSetGeneratorOffset failed");
    status = aclrandGenerateUniform(gen2, output2, n);
    TEST_ASSERT(stats, status == ACLRAND_STATUS_SUCCESS, "aclrandGenerateUniform failed");
    ret = aclrandDestroyGenerator(gen2);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandDestroyGenerator failed");

    // Verify both results are identical
    TEST_ASSERT_ARRAY_EQ(stats, output1, output2, n, "results not reproducible");

    TEST_CASE_PASS(stats, "test_generate_uniform_reproducibility");
}

// Test unsupported RNG types
void test_generate_uniform_unsupported_rng(aclrtStream stream, OpsRandTest::TestStats& stats)
{
    TEST_CASE_BEGIN("test_generate_uniform_unsupported_rng");

    float output[10];
    aclrandStatus_t status;

    // Test MRG32K3A (not supported)
    {
        aclrandGenerator_t gen;
        aclrandStatus_t ret = aclrandCreateGenerator(&gen, ACLRAND_RNG_PSEUDO_MRG32K3A);
        TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandCreateGenerator failed");
        status = aclrandGenerateUniform(gen, output, 10);
        TEST_ASSERT(stats, status == ACLRAND_STATUS_TYPE_ERROR,
                    "MRG32K3A should return TYPE_NOT_SUPPORTED");
        aclrandDestroyGenerator(gen);
    }

    // Test quasi-random SOBOL32 (not supported)
    {
        aclrandGenerator_t gen;
        aclrandStatus_t ret = aclrandCreateGenerator(&gen, ACLRAND_RNG_QUASI_SOBOL32);
        TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandCreateGenerator failed");
        status = aclrandGenerateUniform(gen, output, 10);
        TEST_ASSERT(stats, status == ACLRAND_STATUS_TYPE_ERROR,
                    "SOBOL32 should return TYPE_NOT_SUPPORTED");
        aclrandDestroyGenerator(gen);
    }

    // Test PHILOX (supported)
    {
        aclrandGenerator_t gen;
        aclrandStatus_t ret = aclrandCreateGenerator(&gen, ACLRAND_RNG_PSEUDO_PHILOX4_32_10);
        TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandCreateGenerator failed");
        status = aclrandGenerateUniform(gen, output, 10);
        TEST_ASSERT(stats, status == ACLRAND_STATUS_SUCCESS,
                    "PHILOX4_32_10 should succeed");
        aclrandDestroyGenerator(gen);
    }

    TEST_CASE_PASS(stats, "test_generate_uniform_unsupported_rng");
}

namespace {

// 单次生成 2n 个元素必须与同一 seed/offset 下连续两次 n 个元素的拼接逐位相同:
// 推进量少算会与第一段重叠, 多算会跳值, 两种情况都会失配
void AssertOffsetAdvanceMatchesConsumption(
    uint64_t seed, uint64_t offset, uint64_t n, const float* first, const float* second,
    OpsRandTest::TestStats& stats)
{
    std::vector<float> single(2 * n);
    std::vector<float> combined(2 * n);
    for (uint64_t i = 0; i < n; ++i) {
        combined[i] = first[i];
        combined[n + i] = second[i];
    }

    aclrandGenerator_t gen;
    aclrandStatus_t ret = aclrandCreateGenerator(&gen, ACLRAND_RNG_PSEUDO_PHILOX4_32_10);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandCreateGenerator failed");
    ret = aclrandSetGeneratorSeed(gen, seed);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandSetGeneratorSeed failed");
    ret = aclrandSetGeneratorOffset(gen, offset);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandSetGeneratorOffset failed");
    aclrandStatus_t status = aclrandGenerateUniform(gen, single.data(), 2 * n);
    TEST_ASSERT(stats, status == ACLRAND_STATUS_SUCCESS, "single 2n aclrandGenerateUniform failed");
    ret = aclrandDestroyGenerator(gen);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandDestroyGenerator failed");

    TEST_ASSERT_ARRAY_EQ(
        stats, single.data(), combined.data(), 2 * n, "offset advance does not match consumed counters");
}

} // namespace

// Test that consecutive calls on one generator consume the stream instead of replaying it
void test_generate_uniform_advances_offset(aclrtStream stream, OpsRandTest::TestStats& stats)
{
    TEST_CASE_BEGIN("test_generate_uniform_advances_offset");

    const uint64_t n = 64;
    const uint64_t seed = 1234; // 测试用固定 seed
    const uint64_t offset = 7;  // 测试用固定起始 offset
    float first[n];
    float second[n];
    float replay[n];

    aclrandGenerator_t gen;
    aclrandStatus_t ret = aclrandCreateGenerator(&gen, ACLRAND_RNG_PSEUDO_PHILOX4_32_10);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandCreateGenerator failed");
    ret = aclrandSetGeneratorSeed(gen, seed);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandSetGeneratorSeed failed");
    ret = aclrandSetGeneratorOffset(gen, offset);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandSetGeneratorOffset failed");

    aclrandStatus_t status = aclrandGenerateUniform(gen, first, n);
    TEST_ASSERT(stats, status == ACLRAND_STATUS_SUCCESS, "first aclrandGenerateUniform failed");
    status = aclrandGenerateUniform(gen, second, n);
    TEST_ASSERT(stats, status == ACLRAND_STATUS_SUCCESS, "second aclrandGenerateUniform failed");

    // 有状态随机流: 第二次调用必须继续消费序列, 不能重放第一段
    bool differs = false;
    for (uint64_t i = 0; i < n; ++i) {
        if (first[i] != second[i]) {
            differs = true;
            break;
        }
    }
    TEST_ASSERT(stats, differs, "consecutive calls replayed the same sequence (offset not advanced)");
    AssertOffsetAdvanceMatchesConsumption(seed, offset, n, first, second, stats);

    // 显式复位 offset 后应逐位重放第一段, 保证可复现语义不被推进破坏
    ret = aclrandSetGeneratorOffset(gen, offset);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandSetGeneratorOffset failed");
    status = aclrandGenerateUniform(gen, replay, n);
    TEST_ASSERT(stats, status == ACLRAND_STATUS_SUCCESS, "replay aclrandGenerateUniform failed");
    TEST_ASSERT_ARRAY_EQ(stats, first, replay, n, "offset reset did not replay the first sequence");

    ret = aclrandDestroyGenerator(gen);
    TEST_ASSERT(stats, ret == ACLRAND_STATUS_SUCCESS, "aclrandDestroyGenerator failed");

    TEST_CASE_PASS(stats, "test_generate_uniform_advances_offset");
}

void test_generate_uniform_carries_offset(aclrtStream stream, OpsRandTest::TestStats& stats)
{
    TEST_CASE_BEGIN("test_generate_uniform_carries_offset");

    constexpr size_t n = 64;
    constexpr uint64_t seed = 12345;
    // Each Philox counter yields four values. The first call reaches the wrap point exactly.
    constexpr size_t offset = std::numeric_limits<size_t>::max() - (n / 4 - 1);
    float first[n];
    float second[n];
    float single[2 * n];

    aclrandGenerator_t generator = nullptr;
    TEST_ASSERT(stats,
        aclrandCreateGenerator(&generator, ACLRAND_RNG_PSEUDO_PHILOX4_32_10) == ACLRAND_STATUS_SUCCESS,
        "aclrandCreateGenerator failed");
    TEST_ASSERT(stats, aclrandSetGeneratorStream(generator, stream) == ACLRAND_STATUS_SUCCESS,
        "aclrandSetGeneratorStream failed");
    TEST_ASSERT(stats, aclrandSetGeneratorSeed(generator, seed) == ACLRAND_STATUS_SUCCESS,
        "aclrandSetGeneratorSeed failed");
    TEST_ASSERT(stats, aclrandSetGeneratorOffset(generator, offset) == ACLRAND_STATUS_SUCCESS,
        "aclrandSetGeneratorOffset failed");
    TEST_ASSERT(stats, aclrandGenerateUniform(generator, first, n) == ACLRAND_STATUS_SUCCESS,
        "first aclrandGenerateUniform failed");
    TEST_ASSERT(stats, aclrandGenerateUniform(generator, second, n) == ACLRAND_STATUS_SUCCESS,
        "second aclrandGenerateUniform failed");

    TEST_ASSERT(stats, aclrandSetGeneratorOffset(generator, offset) == ACLRAND_STATUS_SUCCESS,
        "aclrandSetGeneratorOffset failed to reset the counter");
    TEST_ASSERT(stats, aclrandGenerateUniform(generator, single, 2 * n) == ACLRAND_STATUS_SUCCESS,
        "single 2n aclrandGenerateUniform failed");
    TEST_ASSERT(stats, aclrandDestroyGenerator(generator) == ACLRAND_STATUS_SUCCESS,
        "aclrandDestroyGenerator failed");

    TEST_ASSERT_ARRAY_EQ(stats, first, single, n, "reset offset did not clear the counter high half");
    TEST_ASSERT_ARRAY_EQ(stats, second, single + n, n, "offset carry did not match the contiguous sequence");

    TEST_CASE_PASS(stats, "test_generate_uniform_carries_offset");
}

void test_xorwow_defaults(aclrtStream stream, OpsRandTest::TestStats& stats)
{
    TEST_CASE_BEGIN("test_xorwow_defaults");
    // cuRAND 10.4.0, PSEUDO_DEFAULT, seed 0, offset 0.
    const float expected[] = {0.740219355f, 0.920993805f, 0.0390204899f, 0.968962908f,
                              0.925140560f, 0.446350098f, 0.667319179f, 0.109930679f};
    for (auto create : {aclrandCreateGenerator, aclrandCreateGeneratorHost}) {
        for (auto type : {ACLRAND_RNG_PSEUDO_DEFAULT, ACLRAND_RNG_PSEUDO_XORWOW}) {
            aclrandGenerator_t gen = nullptr;
            TEST_ASSERT(stats, create(&gen, type) == ACLRAND_STATUS_SUCCESS, "create XORWOW");
            TEST_ASSERT(stats, aclrandSetGeneratorStream(gen, stream) == ACLRAND_STATUS_SUCCESS, "set stream");
            float values[8];
            TEST_ASSERT(stats, aclrandGenerateUniform(gen, values, 3) == ACLRAND_STATUS_SUCCESS, "first chunk");
            TEST_ASSERT(stats, aclrandGenerateUniform(gen, values + 3, 5) == ACLRAND_STATUS_SUCCESS, "second chunk");
            TEST_ASSERT_ARRAY_EQ(stats, values, expected, 8, "default sequence differs from cuRAND XORWOW");
            TEST_ASSERT(stats, aclrandDestroyGenerator(gen) == ACLRAND_STATUS_SUCCESS, "destroy XORWOW");
        }
    }
    TEST_CASE_PASS(stats, "test_xorwow_defaults");
}

void test_xorwow_stream_boundary(aclrtStream stream, OpsRandTest::TestStats& stats)
{
    TEST_CASE_BEGIN("test_xorwow_stream_boundary");
    // A seed with a nonzero high word. Stream 4095 is followed by the next row of stream 0.
    constexpr uint64_t seed = 245689001205ULL;
    constexpr size_t start = 4094;
    const float expected[] = {0.758614361f, 0.218459010f, 0.696462512f, 0.752918065f, 0.0827565491f};
    std::vector<float> values(8195);
    std::vector<float> reference(values.size());
    for (auto create : {aclrandCreateGeneratorHost, aclrandCreateGenerator}) {
        aclrandGenerator_t gen = nullptr;
        TEST_ASSERT(stats, create(&gen, ACLRAND_RNG_PSEUDO_DEFAULT) == ACLRAND_STATUS_SUCCESS, "create default");
        TEST_ASSERT(stats, aclrandSetGeneratorSeed(gen, seed) == ACLRAND_STATUS_SUCCESS, "set seed");
        TEST_ASSERT(stats, aclrandSetGeneratorOffset(gen, start) == ACLRAND_STATUS_SUCCESS, "set offset");
        TEST_ASSERT(stats, aclrandGenerateUniform(gen, values.data(), values.size()) == ACLRAND_STATUS_SUCCESS,
                    "generate across multiple rows");
        TEST_ASSERT_ARRAY_EQ(stats, values.data(), expected, 5, "wrong sequence at stream boundary");
        if (create == aclrandCreateGeneratorHost) {
            reference = values;
        } else {
            TEST_ASSERT_ARRAY_EQ(stats, values.data(), reference.data(), values.size(), "Host and device differ");
        }
        TEST_ASSERT(stats, aclrandSetGeneratorOffset(gen, start) == ACLRAND_STATUS_SUCCESS, "rewind");
        TEST_ASSERT(stats, aclrandGenerateUniform(gen, values.data(), 2) == ACLRAND_STATUS_SUCCESS, "row end");
        TEST_ASSERT(stats, aclrandGenerateUniform(gen, values.data() + 2, values.size() - 2) == ACLRAND_STATUS_SUCCESS,
                    "next row");
        TEST_ASSERT_ARRAY_EQ(stats, values.data(), reference.data(), values.size(), "split output differs");
        TEST_ASSERT(stats, aclrandDestroyGenerator(gen) == ACLRAND_STATUS_SUCCESS, "destroy default");
    }
    TEST_CASE_PASS(stats, "test_xorwow_stream_boundary");
}

void test_xorwow_sync_cleanup(OpsRandTest::TestStats& stats)
{
    TEST_CASE_BEGIN("test_xorwow_sync_cleanup");
    using opsrand::xorwow::checkDeviceSync;
    int buffer = 0;
    const aclError releaseStatuses[] = {ACL_SUCCESS, ACL_ERROR_RT_PARAM_INVALID};
    for (aclError releaseStatus : releaseStatuses) {
        int calls = 0;
        void* released = nullptr;
        auto releaseWithSync = [&](void* ptr) {
            ++calls;
            released = ptr;
            return releaseStatus;
        };
        TEST_ASSERT(stats, checkDeviceSync(ACL_SUCCESS, &buffer, releaseWithSync) == ACL_SUCCESS && calls == 0,
                    "successful synchronization must keep the buffer for output copy");
        const aclError result = checkDeviceSync(ACL_ERROR_RT_AICORE_TIMEOUT, &buffer, releaseWithSync);
        TEST_ASSERT(stats, result == ACL_ERROR_RT_AICORE_TIMEOUT, "cleanup masked the synchronization error");
        TEST_ASSERT(stats, calls == 1 && released == &buffer, "expected one synchronized release of the buffer");
    }
    TEST_CASE_PASS(stats, "test_xorwow_sync_cleanup");
}

void test_xorwow_offset_wrap(OpsRandTest::TestStats& stats)
{
    TEST_CASE_BEGIN("test_xorwow_offset_wrap");
    // cuRAND Host XORWOW at offset 2^64 - 3. Three streams start in the last row.
    const float first[] = {0.794517875f, 0.935394168f, 0.124421388f, 0.740219355f, 0.920993805f};
    const float next[] = {0.0735763386f, 0.216414034f, 0.320433348f, 0.438451141f, 0.460364431f};
    for (auto create : {aclrandCreateGeneratorHost, aclrandCreateGenerator}) {
        aclrandGenerator_t gen = nullptr;
        TEST_ASSERT(stats, create(&gen, ACLRAND_RNG_PSEUDO_XORWOW) == ACLRAND_STATUS_SUCCESS, "create XORWOW");
        const size_t offset = std::numeric_limits<size_t>::max() - 2;
        TEST_ASSERT(stats, aclrandSetGeneratorOffset(gen, offset) == ACLRAND_STATUS_SUCCESS, "set large offset");
        std::vector<float> values(4101);
        TEST_ASSERT(stats, aclrandGenerateUniform(gen, values.data(), 3) == ACLRAND_STATUS_SUCCESS, "last lanes");
        TEST_ASSERT(stats, aclrandGenerateUniform(gen, values.data() + 3, values.size() - 3) == ACLRAND_STATUS_SUCCESS,
                    "wrapped lanes");
        TEST_ASSERT_ARRAY_EQ(stats, values.data(), first, 5, "wrong initial stream positions");
        TEST_ASSERT_ARRAY_EQ(stats, values.data() + 4096, next, 5, "lost stream positions after offset wrap");
        TEST_ASSERT(stats, aclrandDestroyGenerator(gen) == ACLRAND_STATUS_SUCCESS, "destroy XORWOW");
    }
    TEST_CASE_PASS(stats, "test_xorwow_offset_wrap");
}

void test_generator_types(OpsRandTest::TestStats& stats)
{
    TEST_CASE_BEGIN("test_generator_types");
    static_assert(ACLRAND_RNG_PSEUDO_MRG32K3A == 102, "MRG32K3A ID changed");
    static_assert(ACLRAND_RNG_PSEUDO_MTGP32 == 103, "MTGP32 ID changed");
    static_assert(ACLRAND_RNG_PSEUDO_PHILOX4_32_10 == 104, "Philox ID changed");
    static_assert(ACLRAND_RNG_PSEUDO_MT19937 == 105, "MT19937 ID changed");
    const aclrandRngType_t types[] = {
        ACLRAND_RNG_TEST, ACLRAND_RNG_PSEUDO_DEFAULT, ACLRAND_RNG_PSEUDO_XORWOW, ACLRAND_RNG_PSEUDO_MRG32K3A,
        ACLRAND_RNG_PSEUDO_MTGP32, ACLRAND_RNG_PSEUDO_MT19937, ACLRAND_RNG_PSEUDO_PHILOX4_32_10,
        ACLRAND_RNG_QUASI_DEFAULT, ACLRAND_RNG_QUASI_SOBOL32, ACLRAND_RNG_QUASI_SCRAMBLED_SOBOL32,
        ACLRAND_RNG_QUASI_SOBOL64, ACLRAND_RNG_QUASI_SCRAMBLED_SOBOL64};
    for (auto create : {aclrandCreateGenerator, aclrandCreateGeneratorHost}) {
        for (auto type : types) {
            aclrandGenerator_t gen = nullptr;
            TEST_ASSERT(stats, create(&gen, type) == ACLRAND_STATUS_SUCCESS && gen, "known type rejected");
            TEST_ASSERT(stats, aclrandDestroyGenerator(gen) == ACLRAND_STATUS_SUCCESS, "destroy failed");
        }
    }
    TEST_CASE_PASS(stats, "test_generator_types");
}

void test_generator_invalid_type(OpsRandTest::TestStats& stats)
{
    TEST_CASE_BEGIN("test_generator_invalid_type");
    for (auto create : {aclrandCreateGenerator, aclrandCreateGeneratorHost}) {
        aclrandGenerator_t gen = nullptr;
        TEST_ASSERT(stats, create(&gen, ACLRAND_RNG_PSEUDO_DEFAULT) == ACLRAND_STATUS_SUCCESS, "create failed");
        const auto previous = gen;
        for (int type : {99, 106, 199, 205}) {
            TEST_ASSERT(stats, create(&gen, static_cast<aclrandRngType_t>(type)) == ACLRAND_STATUS_TYPE_ERROR,
                        "invalid type accepted");
            TEST_ASSERT(stats, gen == previous, "failed creation changed the output slot");
        }
        TEST_ASSERT(stats, aclrandDestroyGenerator(gen) == ACLRAND_STATUS_SUCCESS, "destroy failed");
    }
    TEST_CASE_PASS(stats, "test_generator_invalid_type");
}

void test_create_generator_host(OpsRandTest::TestStats& stats)
{
    TEST_CASE_BEGIN("test_create_generator_host");
    TEST_ASSERT(stats, aclrandCreateGeneratorHost(nullptr, ACLRAND_RNG_PSEUDO_DEFAULT) ==
                    ACLRAND_STATUS_NOT_INITIALIZED, "null Host output");
    aclrandGenerator_t gen = nullptr;
    TEST_ASSERT(stats, aclrandCreateGeneratorHost(&gen, ACLRAND_RNG_PSEUDO_DEFAULT) == ACLRAND_STATUS_SUCCESS,
                "create Host generator");
    float output[8];
    TEST_ASSERT(stats, aclrandGenerateUniform(gen, output, 8) == ACLRAND_STATUS_SUCCESS, "Host generation failed");
    for (float value : output) {
        TEST_ASSERT(stats, value > 0.0f && value <= 1.0f, "Host value out of range");
    }
    TEST_ASSERT(stats, aclrandDestroyGenerator(gen) == ACLRAND_STATUS_SUCCESS, "destroy Host generator");
    TEST_CASE_PASS(stats, "test_create_generator_host");
}

void test_host_philox_sequence(OpsRandTest::TestStats& stats)
{
    TEST_CASE_BEGIN("test_host_philox_sequence");
    // cuRAND Host Philox4x32-10, seed 0, offset 0. Split the first block across calls.
    const float expected[] = {0.39904648f, 0.88052022f, 0.73571277f, 0.60548186f,
                              0.51667917f, 0.93965811f, 0.058986682f, 0.51550996f};
    aclrandGenerator_t gen = nullptr;
    TEST_ASSERT(stats, aclrandCreateGeneratorHost(&gen, ACLRAND_RNG_PSEUDO_PHILOX4_32_10) ==
                    ACLRAND_STATUS_SUCCESS, "create Host Philox");
    float values[8];
    TEST_ASSERT(stats, aclrandGenerateUniform(gen, values, 3) == ACLRAND_STATUS_SUCCESS, "first chunk");
    TEST_ASSERT(stats, aclrandGenerateUniform(gen, values + 3, 5) == ACLRAND_STATUS_SUCCESS, "second chunk");
    TEST_ASSERT_ARRAY_EQ(stats, values, expected, 8, "Host Philox sequence");
    TEST_ASSERT(stats, aclrandSetGeneratorOffset(gen, 1) == ACLRAND_STATUS_SUCCESS, "reset offset");
    TEST_ASSERT(stats, aclrandGenerateUniform(gen, values, 7) == ACLRAND_STATUS_SUCCESS, "replay");
    TEST_ASSERT_ARRAY_EQ(stats, values, expected + 1, 7, "Host offset must count individual values");
    TEST_ASSERT(stats, aclrandDestroyGenerator(gen) == ACLRAND_STATUS_SUCCESS, "destroy Host Philox");
    TEST_CASE_PASS(stats, "test_host_philox_sequence");
}

void test_host_philox_oversized_output(OpsRandTest::TestStats& stats)
{
    TEST_CASE_BEGIN("test_host_philox_oversized_output");
    aclrandGenerator_t gen = nullptr;
    TEST_ASSERT(stats, aclrandCreateGeneratorHost(&gen, ACLRAND_RNG_PSEUDO_PHILOX4_32_10) ==
                    ACLRAND_STATUS_SUCCESS, "create Host Philox");
    constexpr size_t offset = 3;
    TEST_ASSERT(stats, aclrandSetGeneratorOffset(gen, offset) == ACLRAND_STATUS_SUCCESS, "set offset");
    const size_t maxSize = std::numeric_limits<size_t>::max();
    const size_t lengths[] = {(size_t{1} << 30) + 1, maxSize / sizeof(float) + 1, maxSize};
    float value = -1.0f;
    for (size_t n : lengths) {
        TEST_ASSERT(stats, aclrandGenerateUniform(gen, &value, n) == ACLRAND_STATUS_OUT_OF_RANGE,
                    "oversized Host Philox output must be rejected");
        TEST_ASSERT(stats, value == -1.0f, "failed generation changed the output");
    }
    float replay = 0.0f;
    TEST_ASSERT(stats, aclrandGenerateUniform(gen, &value, 1) == ACLRAND_STATUS_SUCCESS, "generate after error");
    TEST_ASSERT(stats, aclrandSetGeneratorOffset(gen, offset) == ACLRAND_STATUS_SUCCESS, "rewind");
    TEST_ASSERT(stats, aclrandGenerateUniform(gen, &replay, 1) == ACLRAND_STATUS_SUCCESS && value == replay,
                "failed generation advanced the Host Philox sequence");
    TEST_ASSERT(stats, aclrandDestroyGenerator(gen) == ACLRAND_STATUS_SUCCESS, "destroy Host Philox");
    TEST_CASE_PASS(stats, "test_host_philox_oversized_output");
}

void test_host_unsupported_rng(OpsRandTest::TestStats& stats)
{
    TEST_CASE_BEGIN("test_host_unsupported_rng");
    aclrandGenerator_t gen = nullptr;
    TEST_ASSERT(stats, aclrandCreateGeneratorHost(&gen, ACLRAND_RNG_QUASI_SOBOL32) == ACLRAND_STATUS_SUCCESS,
                "create Host Sobol32 handle");
    float value = -1.0f;
    TEST_ASSERT(stats, aclrandGenerateUniform(gen, &value, 1) == ACLRAND_STATUS_TYPE_ERROR && value == -1.0f,
                "unsupported algorithm must not fall back to Philox");
    TEST_ASSERT(stats, aclrandDestroyGenerator(gen) == ACLRAND_STATUS_SUCCESS, "destroy Host Sobol32 handle");
    TEST_CASE_PASS(stats, "test_host_unsupported_rng");
}

void test_destroy_independent_generators(OpsRandTest::TestStats& stats)
{
    TEST_CASE_BEGIN("test_destroy_independent_generators");
    aclrandGenerator_t gen = nullptr;
    TEST_ASSERT(stats, aclrandCreateGeneratorHost(&gen, ACLRAND_RNG_PSEUDO_DEFAULT) == ACLRAND_STATUS_SUCCESS,
                "create first handle");
    const auto first = gen;
    TEST_ASSERT(stats, aclrandCreateGeneratorHost(&gen, ACLRAND_RNG_PSEUDO_DEFAULT) == ACLRAND_STATUS_SUCCESS &&
                    gen != first, "create independent handle");
    TEST_ASSERT(stats, aclrandDestroyGenerator(first) == ACLRAND_STATUS_SUCCESS, "destroy first handle");
    float value;
    TEST_ASSERT(stats, aclrandGenerateUniform(gen, &value, 1) == ACLRAND_STATUS_SUCCESS, "second handle invalidated");
    TEST_ASSERT(stats, aclrandDestroyGenerator(gen) == ACLRAND_STATUS_SUCCESS, "destroy second handle");
    TEST_CASE_PASS(stats, "test_destroy_independent_generators");
}

void test_get_version(OpsRandTest::TestStats& stats)
{
    TEST_CASE_BEGIN("test_get_version");
    static_assert(std::is_same<decltype(&aclrandGetVersion), aclrandStatus_t (*)(int*)>::value,
                  "aclrandGetVersion must accept an int output");
    int output[] = {12345, -1, 67890};
    for (int i = 0; i < 2; ++i) {
        TEST_ASSERT(stats, aclrandGetVersion(&output[1]) == ACLRAND_STATUS_SUCCESS && output[1] == ACLRAND_VERSION,
                    "unexpected API version");
        TEST_ASSERT(stats, output[0] == 12345 && output[2] == 67890, "version write exceeded one int");
    }
    TEST_ASSERT(stats, aclrandGetVersion(nullptr) == ACLRAND_STATUS_INTERNAL_ERROR, "null version output");
    TEST_CASE_PASS(stats, "test_get_version");
}

void test_get_property(OpsRandTest::TestStats& stats)
{
    TEST_CASE_BEGIN("test_get_property");
    int major = -1;
    int minor = -1;
    int patch = -1;
    TEST_ASSERT(stats, aclrandGetProperty(ACLRAND_MAJOR_VERSION, &major) == ACLRAND_STATUS_SUCCESS &&
                    major == ACLRAND_VERSION_MAJOR, "wrong major version");
    TEST_ASSERT(stats, aclrandGetProperty(ACLRAND_MINOR_VERSION, &minor) == ACLRAND_STATUS_SUCCESS &&
                    minor == ACLRAND_VERSION_MINOR, "wrong minor version");
    TEST_ASSERT(stats, aclrandGetProperty(ACLRAND_PATCH_LEVEL, &patch) == ACLRAND_STATUS_SUCCESS &&
                    patch == ACLRAND_VERSION_PATCH, "wrong patch level");
    int version = 0;
    TEST_ASSERT(stats, aclrandGetVersion(&version) == ACLRAND_STATUS_SUCCESS &&
                    version == major * 1000 + minor * 100 + patch, "inconsistent API version");
    TEST_CASE_PASS(stats, "test_get_property");
}

void test_get_property_invalid(OpsRandTest::TestStats& stats)
{
    TEST_CASE_BEGIN("test_get_property_invalid");
    int value = -1;
    const auto invalid = static_cast<aclrandLibraryPropertyType_t>(3);
    TEST_ASSERT(stats, aclrandGetProperty(invalid, &value) == ACLRAND_STATUS_OUT_OF_RANGE && value == -1,
                "invalid property changed the output");
    TEST_ASSERT(stats, aclrandGetProperty(invalid, nullptr) == ACLRAND_STATUS_OUT_OF_RANGE, "check property first");
    TEST_ASSERT(stats, aclrandGetProperty(ACLRAND_MAJOR_VERSION, nullptr) == ACLRAND_STATUS_INTERNAL_ERROR,
                "null property output");
    TEST_CASE_PASS(stats, "test_get_property_invalid");
}

void run_all_tests(aclrtStream stream, OpsRandTest::TestStats& stats)
{
    test_create_generator(stream, stats);
    test_create_null_generator(stream, stats);
    test_xorwow_defaults(stream, stats);
    test_xorwow_stream_boundary(stream, stats);
    test_xorwow_offset_wrap(stats);
    test_xorwow_sync_cleanup(stats);
    test_generator_types(stats);
    test_generator_invalid_type(stats);
    test_create_generator_host(stats);
    test_host_philox_sequence(stats);
    test_host_philox_oversized_output(stats);
    test_host_unsupported_rng(stats);
    test_destroy_independent_generators(stats);
    test_get_version(stats);
    test_get_property(stats);
    test_get_property_invalid(stats);
    test_set_seed(stream, stats);
    test_set_offset(stream, stats);
    test_set_stream(stream, stats);
    test_destroy_null_generator(stream, stats);
    test_generate_uniform(stream, stats);
    test_generate_uniform_null(stream, stats);
    test_generate_uniform_reproducibility(stream, stats);
    test_generate_uniform_unsupported_rng(stream, stats);
    test_generate_uniform_advances_offset(stream, stats);
    test_generate_uniform_carries_offset(stream, stats);
}

} // namespace GeneratorTest

// Auto-register to test framework
REGISTER_API_TEST(Generator)
