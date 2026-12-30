# AI Core Operator Development Guide

> Description:
>
> 1. For details about the basic concepts involved in operator development, such as Tiling, Kernel, and Ascend C APIs, refer to [Ascend C Operator Development](https://hiascend.com/document/redirect/CannCommunityOpdevAscendC).
> 2. An AI Core operator is an operator developed using the Ascend C language and runs on the AI Core hardware unit.

This guide uses the random number operator in the ops-rand project as an example to describe the new operator development process and the deliverables involved.

1. [Project Creation](#project-creation): Before you develop an operator, complete environment deployment and create an operator directory.
2. [Operator Definition](#operator-definition): operator function description and prototype definition.
3. [Tiling Implementation](#tiling-implementation): implements the Tiling policy on the host side.
4. [Kernel Implementation](#kernel-implementation): implements the operator kernel function on the device side.
5. [Compilation and Deployment](#compilation-and-deployment): compiles and installs the custom operator through the project build script.
6. [Operator Verification](#operator-verification): verifies the functions of the custom operator through common operator invocation modes.

## Project Creation

### Environment Deployment

Before you develop an operator, refer to [Environment Deployment](../context/quick_install.md) to complete the basic environment setup.

### Directory Creation

Create a new operator directory in the `src` directory. The directory name is the lowercase underscore form of the operator name.

```bash
# Create the operator directory.
mkdir -p src/${op_name}
mkdir -p src/${op_name}/arch35
mkdir -p src/${op_name}/tests
```

After the creation is complete, the directory structure is as follows:

```text
${op_name}/                              # Lowercase underscore form of the operator name
├── CMakeLists.txt                       # Operator build configuration file
├── ${op_name}.cpp                       # Kernel entry file
├── arch35/                              # Ascend950-specific implementation
│   └── ${op_name}.h                     # Kernel implementation header file
└── tests/                               # Test case directory
    ├── CMakeLists.txt
    └── test_${op_name}_example.cpp      # Operator test case
```

## Operator Definition

Before you develop an operator, determine the function and computing logic of the target operator.

The following uses the `stateless_random_uniform_v2` operator as an example:

- **Function**: Generating stateless uniformly distributed random numbers
- **Inputs**: seed (random seed), offset (offset value), and shape (output shape)
- **Output**: A tensor filled with random numbers
- **Supported data types**: FP32, FP16, and BF16

### API Definition

The internal API is declared in `src/internal/ops_impl.h` (the external `aclrand*` APIs are declared in `include/cann_ops_rand.h`):

```cpp
#ifdef __cplusplus
extern "C" {
#endif

/* Stateless uniform random number generation (internal API) */
aclError _aclrandStatelessRandomUniformV2(
    uint64_t seed,
    uint64_t offset,
    int32_t alg,
    void *output,
    uint64_t n,
    aclDataType dtype,
    aclrtStream stream
);

#ifdef __cplusplus
}
#endif
```

> **Description**:
>
> - The `output` parameter is of the `void*` type, and the actual data type is determined by the `dtype` parameter
> - The `dtype` parameter is an ACL data type enumeration: `ACL_FLOAT`(0)=FP32, `ACL_FLOAT16`(1)=FP16, and `ACL_BF16`(27)=BF16
> - `stream` specifies the ACL stream for Kernel execution. Pass `nullptr` to use the default stream. The API internally waits for the Kernel to complete and copies the result back to the host

## Tiling Implementation

### Tiling Introduction

The storage space in the AI Core of an NPU is limited, so the entire tensor data cannot be loaded into the computing unit for processing at once. Therefore, the input tensor needs to be divided into multiple small blocks (tiles) for computing block by block. This process is called Tiling.

### TilingData Structure Definition

Define the TilingData structure in the Kernel implementation header file:

```cpp
// stateless_random_uniform_v2.h
struct StatelessRandomUniformV2TilingData {
    uint32_t tilingKey;          // Tiling identifier, used to distinguish different scenarios
    uint32_t blockNum;           // Number of cores
    uint32_t blockTilingSize;    // Amount of data processed by each core
    uint32_t tailBlockTilingSize; // Amount of data processed by the tail core
    uint32_t ubTilingSize;       // UB tiling size
    uint32_t alg;                // Algorithm type
    uint32_t key[2];             // Philox algorithm key (from seed)
    uint32_t counter[4];         // Philox algorithm counter (from offset)
};
```

> **Description**: The `tilingKey` field identifies different Tiling scenarios so that different processing logic can be selected in the Kernel based on the scenario.

### Tiling Policy Computation

Compute the Tiling parameters on the host side (in the Kernel entry function or before the API call):

```cpp
// Obtain platform information.
auto ascendcPlatform = platform_ascendc::PlatformAscendCManager::GetInstance();
auto coreNum = ascendcPlatform->GetCoreNumAiv();  // Obtain the number of available cores.

// Compute the Block tiling parameters.
constexpr uint32_t CORE_ALIGN_SIZE = 512;  // Core alignment size
constexpr uint32_t MIN_TILING_SIZE = 256;  // Minimum tiling size
constexpr uint32_t BLOCK_SIZE_BYTES = 32;  // Block size (bytes)

// The unit of n, blockTilingSize, and tailBlockTilingSize is element.
constexpr uint32_t outputDtypeSize = sizeof(float);
auto coreAlignFactor = CORE_ALIGN_SIZE / outputDtypeSize;
auto blockFactor = CeilDiv(n, coreNum);
auto blockAlignFactor = CeilDiv(blockFactor, coreAlignFactor) * coreAlignFactor;

if (blockAlignFactor > UINT32_MAX) {
    return ACL_ERROR_INVALID_PARAM;
}
tilingData->blockTilingSize = std::max(static_cast<uint32_t>(blockAlignFactor), MIN_TILING_SIZE);
tilingData->blockNum = CeilDiv(n, tilingData->blockTilingSize);
uint64_t processedSize = static_cast<uint64_t>(tilingData->blockTilingSize) * (tilingData->blockNum - 1);
tilingData->tailBlockTilingSize = static_cast<uint32_t>(n - processedSize);

// Compute the UB tiling parameters.
uint64_t ubSize = 0;
ascendcPlatform->GetCoreMemSize(platform_ascendc::CoreMemType::UB, ubSize);
auto quarterUbSize = ubSize / 4;  // Use 1/4 of the UB space
auto alignFactor = BLOCK_SIZE_BYTES / outputDtypeSize;  // Block alignment factor
tilingData->ubTilingSize = CeilDiv(quarterUbSize / outputDtypeSize, alignFactor) * alignFactor;

// Set the random number seed parameters.
tilingData->key[0] = static_cast<uint32_t>(seed);
tilingData->key[1] = static_cast<uint32_t>(seed >> 32);
tilingData->counter[0] = static_cast<uint32_t>(offset);
tilingData->counter[1] = static_cast<uint32_t>(offset >> 32);
```

## Kernel Implementation

### Kernel Code Structure

The Kernel implementation of the ops-rand project mainly includes the following files:

```text
src/${op_name}/
├── ${op_name}.cpp           # Kernel entry file + API implementation
└── arch35/
    └── ${op_name}.h         # Kernel class implementation
```

### Kernel Class Definition

```cpp
// stateless_random_uniform_v2.h
template <typename T>
class StatelessRandomUniformV2 {
public:
    __aicore__ inline StatelessRandomUniformV2() {}
    __aicore__ inline void Init(
        GM_ADDR y,
        const StatelessRandomUniformV2TilingData* __restrict tilingData,
        TPipe* pipeIn
    );
    __aicore__ inline void Process();

private:
    __aicore__ inline void ParseTilingData(const StatelessRandomUniformV2TilingData* tilingData);
    __aicore__ inline void Skip(const uint64_t count);  // Skip the counter
    __aicore__ inline void DataTypeHandle(LocalTensor<T>& yOutput, const uint32_t calCount);
    __aicore__ inline void CopyOut();

private:
    TPipe* pipe;

    // Queues and buffers
    TQue<QuePosition::VECOUT, BUFFER_NUM> outQueY_;      // Output queue
    TBuf<QuePosition::VECCALC> philoxQueBuf_;            // Philox result buffer
    GlobalTensor<T> outputGm_;                            // Global output tensor

    // Tiling parameters
    uint32_t blockNum_ = 0;
    uint32_t blockTilingSize_ = 0;
    uint32_t ubTilingSize_ = 0;

    // Random number generation state
    uint32_t key_[2] = {0};
    uint32_t counter_[4] = {0};
};
```

### Init Function Implementation

```cpp
template <typename T>
__aicore__ inline void StatelessRandomUniformV2<T>::Init(
    GM_ADDR y,
    const StatelessRandomUniformV2TilingData* tilingData,
    TPipe* pipeIn
) {
    // 1. Parse the Tiling data.
    ParseTilingData(tilingData);

    // 2. Compute the offset of the current core.
    auto blockIdx = GetBlockIdx();
    blockOffset_ = blockTilingSize_ * blockIdx;

    // 3. Handle the tail core case.
    if (blockIdx == blockNum_ - 1) {
        currBlockTilingSize_ = tailBlockTilingSize_;
    } else {
        currBlockTilingSize_ = blockTilingSize_;
    }

    // 4. Initialize the global tensor and queues.
    outputGm_.SetGlobalBuffer((__gm__ T*)y);
    pipe = pipeIn;
    pipe->InitBuffer(outQueY_, BUFFER_NUM, ubTilingSize_ * sizeof(T));
    pipe->InitBuffer(philoxQueBuf_, ubTilingSize_ * sizeof(uint32_t));
}
```

### Process Function Implementation

```cpp
template <typename T>
__aicore__ inline void StatelessRandomUniformV2<T>::Process() {
    // 1. Compute and skip the offset.
    auto groupCnt = (blockOffset_ + RESULT_ELEMENT_CNT - 1) / RESULT_ELEMENT_CNT;
    Skip(groupCnt);

    // 2. Process the data in UB loops.
    ubLoopCnt_ = (currBlockTilingSize_ + ubTilingSize_ - 1) / ubTilingSize_;

    for (auto idx = 0; idx < ubLoopCnt_; idx++) {
        // Handle the tail block.
        currUbTilingSize_ = ubTilingSize_;
        if ((idx == ubLoopCnt_ - 1) && (currBlockTilingSize_ % ubTilingSize_ != 0)) {
            currUbTilingSize_ = currBlockTilingSize_ % ubTilingSize_;
        }

        currOffset_ = blockOffset_ + idx * ubTilingSize_;

        // 3. Generate random numbers.
        LocalTensor<uint32_t> philoxRes = philoxQueBuf_.Get<uint32_t>();
        LocalTensor<T> yOutput = outQueY_.AllocTensor<T>();

        // Generate random numbers using the Philox algorithm.
        PhiloxRandom<10>(
            philoxRes,
            {key_[0], key_[1]},
            {counter_[0], counter_[1], counter_[2], counter_[3]},
            currUbTilingSize_
        );

        // 4. Convert the data type.
        DataTypeHandle(yOutput, currUbTilingSize_);
        outQueY_.EnQue(yOutput);

        // 5. Copy the output.
        CopyOut();

        // 6. Update the counter.
        groupCnt = (currUbTilingSize_ + RESULT_ELEMENT_CNT - 1) / RESULT_ELEMENT_CNT;
        Skip(groupCnt);
    }
}
```

### Data Type Conversion

```cpp
template <typename T>
__aicore__ inline void StatelessRandomUniformV2<T>::DataTypeHandle(
    LocalTensor<T>& yOutput,
    const uint32_t calCount
) {
    if constexpr (AscendC::IsSameType<T, half>::value) {
        // FP16: use 10 mantissa bits and set the exponent to 15
        Uint16ToHalf(yOutput, calCount);
    } else if constexpr (AscendC::IsSameType<T, float>::value) {
        // FP32: use 23 mantissa bits and set the exponent to 127
        Uint32ToFloat(yOutput, calCount);
    } else if constexpr (AscendC::IsSameType<T, bfloat16_t>::value) {
        // BF16: use 7 mantissa bits and set the exponent to 127
        Uint16ToBfloat16(yOutput, calCount);
    }
}
```

### Kernel Entry Function

```cpp
// stateless_random_uniform_v2.cpp
extern "C" __global__ __aicore__ void stateless_random_uniform_v2(
    GM_ADDR y,
    StatelessRandomUniformV2TilingData tilingData
) {
    TPipe pipe;
    StatelessRandomUniformV2<float> op;
    op.Init(y, &tilingData, &pipe);
    op.Process();
}
```

> The actual implementation dispatches three template instances, `float` / `half` / `bfloat16_t`, based on `tilingKey`. The preceding example uses FP32.

### Host-Side API Implementation

```cpp
aclError _aclrandStatelessRandomUniformV2(
    uint64_t seed,
    uint64_t offset,
    int32_t alg,
    void *output,
    uint64_t n,
    aclDataType dtype,
    aclrtStream stream
) {
    // 1. Check parameters: null pointer/zero length, whether dtype is supported, and the maximum length of a single call.
    if (output == nullptr || n == 0) {
        return ACL_ERROR;
    }
    uint32_t dtypeSize = 0;
    uint32_t tilingKey = 0;
    aclError ret = GetDtypeInfo(dtype, dtypeSize, tilingKey);
    if (ret != ACL_SUCCESS) {
        return ret;
    }
    if (n > MAX_OUTPUT_ELEMENTS || n > SIZE_MAX / dtypeSize) {
        return ACL_ERROR_INVALID_PARAM;
    }

    // 2. Allocate device memory based on the number of dtype bytes.
    size_t outputSize = static_cast<size_t>(n) * dtypeSize;
    void *devOut = nullptr;
    if (aclrtMalloc(&devOut, outputSize, ACL_MEM_MALLOC_HUGE_FIRST) != ACL_SUCCESS) {
        return ACL_ERROR;
    }

    // 3. Compute the Tiling parameters.
    StatelessRandomUniformV2TilingData tilingData;
    // ... CalcTilingData(n, dtypeSize, ...) and PackSeedAndOffset(seed, offset, alg, tilingKey, tilingData) ...

    // 4. Launch the Kernel on the specified stream.
    stateless_random_uniform_v2<<<tilingData.blockNum, nullptr, stream>>>(
        reinterpret_cast<uint8_t *>(devOut), tilingData
    );

    // 5. Wait for the Kernel to complete and copy the result back to the host (this API is synchronous).
    if (stream != nullptr) {
        aclrtSynchronizeStream(stream);
    } else {
        aclrtSynchronizeDevice();
    }
    aclrtMemcpy(output, outputSize, devOut, outputSize, ACL_MEMCPY_DEVICE_TO_HOST);

    // 6. Release resources.
    aclrtFree(devOut);

    return ACL_SUCCESS;
}
```

## Compilation and Deployment

After the operator development is complete, compile the operator project to generate the ops-rand installation package.

### Preparations

Refer to [Project Creation](#project-creation) to complete the basic environment setup, and check whether the operator development deliverables are complete.

### Configuring Environment Variables

```bash
# Installation in the default path.
source /usr/local/Ascend/cann/set_env.sh
# Installation in a specified path.
# source ${install_path}/cann/set_env.sh
```

### Compiling the ops-rand Package

Go to the project root directory and run the build command:

```bash
# Compile all operators.
bash build.sh --pkg --soc=ascend950

# Compile a specified operator.
bash build.sh --pkg --soc=ascend950 --ops=${op_name}
```

If the following information is displayed, the compilation is successful:

```bash
Self-extractable archive "cann-950-ops-rand_9.0.0_linux-x86_64.run" successfully created.
```

### Installing the ops-rand Package

```bash
./build_out/cann-${soc_name}-ops-rand_${cann_version}_linux-${arch}.run --full --install-path=${install_path}
```

- ${soc_name}: NPU model name, for example `950`.
- ${cann_version}: CANN version number, for example `9.0.0`.
- ${arch}: CPU architecture, for example `aarch64` and `x86_64`.
- ${install_path}: specified installation path, which must be the same as the toolkit package installation path. The default installation path is the `/usr/local/Ascend` directory.

ops-rand is installed in the `${install_path}/cann` path.

## Operator Verification

```bash
# Compile and run tests.
bash build.sh --ops=${op_name} --run
```

## Notes on Random Number Generation

### Philox Algorithm

ops-rand uses the Philox algorithm to generate random numbers. This algorithm has the following characteristics:

1. **Deterministic**: The same seed and offset produce the same random sequence
2. **Parallel-friendly**: Supports multi-core parallel generation, which is implemented through the counter offset
3. **High quality**: Ensures randomness through multiple rounds of encryption and confusion

### Data Type Conversion Formula

| Data Type | Number of Mantissa Bits | Exponent Value | Conversion Formula |
| :--- | :---: | :---: | :--- |
| FP32 | 23 | 127 | `(exp << 23) | mantissa` - 1.0f |
| FP16 | 10 | 15 | `(exp << 10) | mantissa` - 1.0h |
| BF16 | 7 | 127 | `(exp << 7) | mantissa` - 1.0bf |
