# aclrandCreateGeneratorHost

## 功能说明

创建主机端随机数生成器。无需调用 `aclInit`、设置设备或创建流。调用 `aclrandGenerateUniform` 时，主机 CPU 同步生成随机数并将结果写入主机端数组，不提交设备任务。

## 函数原型

```c
aclrandStatus_t aclrandCreateGeneratorHost(aclrandGenerator_t* generator, aclrandRngType_t rng_type);
```

## 参数和约束

- `generator` 接收新句柄，`rng_type` 指定生成器类型。创建时的类型支持范围、参数检查和返回值与 [aclrandCreateGenerator](create_generator.md) 相同。
- `ACLRAND_RNG_PSEUDO_DEFAULT` 与 `ACLRAND_RNG_PSEUDO_XORWOW` 均使用 XORWOW，与 cuRAND 的默认伪随机生成器一致。
- 主机端和设备端的 Philox 生成器使用不同的偏移量单位，生成的序列可能不同。如需复现旧版设备端默认序列，请调用 [aclrandCreateGenerator](create_generator.md) 并显式指定 `ACLRAND_RNG_PSEUDO_PHILOX4_32_10`，保持种子、偏移量和每次生成的随机数数量与原调用一致。
- 主机端随机数生成器的初始种子和偏移量均为 0。偏移量按单个输出值计量，生成 `n` 个值后前进 `n`。FP32 均匀分布的取值范围为 (0, 1]。设备端 XORWOW 也按单个输出值推进偏移量。
- 使用完毕后调用 [aclrandDestroyGenerator](destroy_generator.md) 销毁生成器。

## 示例

以下代码需包含 `cann_ops_rand.h`。

```c
aclrandGenerator_t generator = NULL;
float values[8];
aclrandStatus_t status = aclrandCreateGeneratorHost(&generator, ACLRAND_RNG_PSEUDO_DEFAULT);
if (status == ACLRAND_STATUS_SUCCESS) {
    status = aclrandGenerateUniform(generator, values, 8);
    aclrandDestroyGenerator(generator);
}
```
