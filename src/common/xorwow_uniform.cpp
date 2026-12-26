/**
 * Copyright (c) 2026 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */

#include "kernel_operator.h"
#include "simt_api/asc_simt.h"
#include "simt_api/device_functions.h"
#include "internal/xorwow.h"

namespace opsrand {
namespace xorwow {
namespace {
constexpr uint32_t THREADS = 128;

__simt_vf__ __aicore__ __launch_bounds__(THREADS) void GenerateVf(
    __gm__ const State* states, __gm__ float* output, uint32_t n)
{
    const uint32_t lane = blockIdx.x * THREADS + threadIdx.x;
    if (lane >= n) {
        return;
    }
    State state;
    for (uint32_t j = 0; j < WORDS; ++j) {
        state.x.v[j] = states[lane].x.v[j];
    }
    state.weyl = states[lane].weyl;
    for (uint32_t i = lane; i < n; i += STREAMS) {
        output[i] = nextUniform(state);
    }
}

__global__ __aicore__ void GenerateKernel(__gm__ const State* states, __gm__ float* output, uint32_t n)
{
    KERNEL_TASK_TYPE_DEFAULT(KERNEL_TYPE_AIV_ONLY);
    asc_vf_call<GenerateVf>(dim3{THREADS, 1, 1}, states, output, n);
}
} // namespace

aclError generateDevice(const State* states, uint32_t lanes, float* output, uint32_t n, aclrtStream stream)
{
    // A single allocation holds the output and an aligned read-only state table.
    constexpr size_t alignment = 256;
    const size_t bytes = static_cast<size_t>(n) * sizeof(float);
    const size_t offset = (bytes + alignment - 1) / alignment * alignment;
    const size_t stateBytes = lanes * sizeof(State);
    void* buffer = nullptr;
    aclError ret = aclrtMalloc(&buffer, offset + stateBytes, ACL_MEM_MALLOC_HUGE_FIRST);
    if (ret != ACL_SUCCESS) {
        return ret;
    }
    auto* deviceStates = reinterpret_cast<State*>(static_cast<uint8_t*>(buffer) + offset);
    ret = aclrtMemcpy(deviceStates, stateBytes, states, stateBytes, ACL_MEMCPY_HOST_TO_DEVICE);
    if (ret == ACL_SUCCESS) {
        const uint32_t blocks = (lanes + THREADS - 1) / THREADS;
        GenerateKernel<<<blocks, nullptr, stream>>>(deviceStates, static_cast<float*>(buffer), n);
        const aclError syncStatus = stream ? aclrtSynchronizeStream(stream) : aclrtSynchronizeDevice();
        ret = checkDeviceSync(syncStatus, buffer, aclrtFreeWithDevSync);
        if (ret != ACL_SUCCESS) {
            return ret;
        }
        ret = aclrtMemcpy(output, bytes, buffer, bytes, ACL_MEMCPY_DEVICE_TO_HOST);
    }
    const aclError freeStatus = aclrtFree(buffer);
    return ret == ACL_SUCCESS ? freeStatus : ret;
}

} // namespace xorwow
} // namespace opsrand
