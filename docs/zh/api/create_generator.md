# aclrandCreateGenerator

## 功能说明

创建设备端随机数生成器。句柄保存在主机端，创建时不启动算子。使用该句柄时，随机数由 Ascend 950PR/950DT 设备生成。初始种子和偏移量均为 0，默认使用当前上下文的默认流。

## 函数原型

```c
aclrandStatus_t aclrandCreateGenerator(aclrandGenerator_t* generator, aclrandRngType_t rng_type);
```

## 参数和约束

- `generator` 为主机端可写的句柄变量地址。成功时写入新句柄，失败时保留原值。重复使用同一输出变量前，请先销毁原生成器或另存原句柄。
- `rng_type` 取自 [cann_ops_rand.h](../../../include/cann_ops_rand.h)。当前 `ACLRAND_RNG_PSEUDO_DEFAULT`、`ACLRAND_RNG_PSEUDO_XORWOW` 和 `ACLRAND_RNG_PSEUDO_PHILOX4_32_10` 支持生成 FP32 均匀分布。其他已定义类型可以创建和销毁，调用 `aclrandGenerateUniform` 时返回 `ACLRAND_STATUS_TYPE_ERROR`。
- `ACLRAND_RNG_PSEUDO_DEFAULT` 与 cuRAND 的默认伪随机生成器一样选择 XORWOW。该算法按 4096 条子序列交错生成，偏移量以单个输出值为单位，取值范围为 (0, 1]。
- 如需复现旧版默认序列，请显式指定 `ACLRAND_RNG_PSEUDO_PHILOX4_32_10`。设备端 Philox 保留原有的计数器偏移单位和 [0, 1) 取值范围。迁移 cuRAND 代码时请使用对应的 ACLRand 枚举名称，部分算法在两个库中的编号不同。
- 调用生成接口前须初始化 ACL 并设置设备。使用完毕后调用 [aclrandDestroyGenerator](destroy_generator.md) 销毁生成器。

## 返回值

| 返回值 | 含义 |
| --- | --- |
| `ACLRAND_STATUS_SUCCESS` | 创建成功 |
| `ACLRAND_STATUS_NOT_INITIALIZED` | 输出地址为空 |
| `ACLRAND_STATUS_TYPE_ERROR` | 未定义的生成器类型 |
| `ACLRAND_STATUS_ALLOCATION_FAILED` | 句柄内存分配失败 |

## 示例

以下代码需包含 `cann_ops_rand.h`。

```c
aclrandGenerator_t generator = NULL;
aclrandStatus_t status = aclrandCreateGenerator(&generator, ACLRAND_RNG_PSEUDO_DEFAULT);
if (status == ACLRAND_STATUS_SUCCESS) {
    status = aclrandDestroyGenerator(generator);
}
```
