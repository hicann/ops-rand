# Operator List

> Description:
>
> - **Operator directory**: The directory name is the lowercase underscore form of the operator name. Each directory carries all deliverables of the operator, including the code implementation and documents. For the directory description, see [Project Directory](./context/dir_structure.md).
> - **Hardware unit for operator execution**: The operators mentioned in the project refer to AI Core operators.

The operator categories and operator list provided by the project are as follows:

| Operator Category | Operator Directory | op_kernel | op_host | op_api | op_graph | Hardware Unit for Operator Execution | Description |
| :--- | :--- | :---: | :---: | :---: | :---: | :--- | :--- |
| rand | [stateless_random_uniform_v2](#stateless_random_uniform_v2) | √ | - | - | - | AI Core | Generates stateless uniformly distributed random numbers. Results are reproducible for a given seed. |

## Operator Details

### stateless_random_uniform_v2

Generates stateless uniformly distributed random numbers. The results are reproducible by specifying the seed.

**Directory location**: `src/stateless_random_uniform_v2/`

**Supported chip**: Ascend 950

**Supported data types**: FP32, FP16, and BF16

**Parameters**:

- seed: random seed (uint64_t)
- offset: offset (uint64_t)
- alg: algorithm type (int32_t. Currently, only 1 is supported, indicating the Philox algorithm. Other values return ACL_ERROR_INVALID_PARAM)
- output: pointer to the output buffer (void*)
- n: number of values to generate (uint64_t)
- dtype: data type (aclDataType, ACL_FLOAT(0)=FP32, ACL_FLOAT16(1)=FP16, and ACL_BF16(27)=BF16)

**Output**:

- output: tensor filled with random numbers. The value range is fixed to [0, 1)

**Features**:

- The same seed and offset produce the same random number sequence
- Applies to scenarios that require reproducible results
- The output range is fixed to [0, 1). A custom range is not supported

## Operator Category Description

### rand Operators

ops-rand is a **random number generation library** provided in the [CANN](https://hiascend.com/software/cann) (Compute Architecture for Neural Networks) operator library. It mainly provides the following functions:

- **stateless_random_uniform_v2**: a stateless uniform random number generator. Specifying the seed ensures that the results are reproducible.

## Supported Chip Versions

| Chip Type | Support Status |
| :--- | :---: |
| Ascend 950PR | √ |
| Ascend 950DT | √ |

> **Description**: This project currently mainly supports Ascend 950 chips. For the support status of other chip versions, follow subsequent updates.

## Quick Start

To quickly try operator invocation, refer to the following documents:

- [Environment Deployment](./context/quick_install.md): setting up the basic environment
- [Operator Invocation](./invocation/quick_op_invocation.md): compiling, deploying, and invoking operators
