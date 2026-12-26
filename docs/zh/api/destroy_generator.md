# aclrandDestroyGenerator

## 功能说明

销毁随机数生成器。可传入 [aclrandCreateGenerator](create_generator.md) 返回的设备端生成器句柄，也可传入 [aclrandCreateGeneratorHost](create_generator_host.md) 返回的主机端生成器句柄。调用方仍需自行释放其管理的输出缓冲区和流。

## 函数原型

```c
aclrandStatus_t aclrandDestroyGenerator(aclrandGenerator_t generator);
```

## 参数和返回值

`generator` 为有效的生成器句柄。传入空句柄返回 `ACLRAND_STATUS_NOT_INITIALIZED`。销毁成功后返回 `ACLRAND_STATUS_SUCCESS`，原句柄及其副本均失效，不可重复销毁。接口按值接收句柄，调用方应在销毁成功后将原变量置空。

## 示例

以下代码需包含 `cann_ops_rand.h`。

```c
aclrandGenerator_t generator = NULL;
aclrandStatus_t status = aclrandCreateGeneratorHost(&generator, ACLRAND_RNG_PSEUDO_DEFAULT);
if (status == ACLRAND_STATUS_SUCCESS) {
    status = aclrandDestroyGenerator(generator);
    if (status == ACLRAND_STATUS_SUCCESS) {
        generator = NULL;
    }
}
```
