# aclrandGetProperty

## 功能说明

每次查询当前加载的 ops-rand 库的一个 API 版本分量。版本来源与 [aclrandGetVersion](get_version.md) 一致，无需创建生成器或初始化 ACL。

## 函数原型

```c
aclrandStatus_t aclrandGetProperty(aclrandLibraryPropertyType_t type, int* value);
```

## 参数和返回值

`value` 指向 Host 侧可写的 `int` 变量。`type` 指定以下属性之一。

| 属性 | 含义 | 对应的构建宏 |
| --- | --- | --- |
| `ACLRAND_MAJOR_VERSION` | 主版本号 | `ACLRAND_VERSION_MAJOR` |
| `ACLRAND_MINOR_VERSION` | 次版本号 | `ACLRAND_VERSION_MINOR` |
| `ACLRAND_PATCH_LEVEL` | 补丁号 | `ACLRAND_VERSION_PATCH` |

成功时写入对应的值并返回 `ACLRAND_STATUS_SUCCESS`。未知属性返回 `ACLRAND_STATUS_OUT_OF_RANGE`，属性有效但输出地址为空时返回 `ACLRAND_STATUS_INTERNAL_ERROR`。调用失败时不写入输出。

## 示例

以下代码需包含 `cann_ops_rand.h`。

```c
int major = 0;
int minor = 0;
int patch = 0;
aclrandStatus_t status = aclrandGetProperty(ACLRAND_MAJOR_VERSION, &major);
if (status == ACLRAND_STATUS_SUCCESS) {
    status = aclrandGetProperty(ACLRAND_MINOR_VERSION, &minor);
}
if (status == ACLRAND_STATUS_SUCCESS) {
    status = aclrandGetProperty(ACLRAND_PATCH_LEVEL, &patch);
}
```
