# aclrandGetVersion

## 功能说明

一次查询当前加载的 ops-rand 库的 API 版本。无需创建生成器或初始化 ACL。

## 函数原型

```c
aclrandStatus_t aclrandGetVersion(int* version);
```

## 参数和返回值

`version` 指向 Host 侧可写的 `int` 变量。查询成功返回 `ACLRAND_STATUS_SUCCESS`，传入空指针返回 `ACLRAND_STATUS_INTERNAL_ERROR`。

版本按 `major × 1000 + minor × 100 + patch` 编码，与 cuRAND 的编码规则一致。例如，API 版本 1.0.0 对应 1000，1.2.3 对应 1203。版本来自库构建时的 `ACLRAND_VERSION`，与 CANN 安装包版本独立。需要单独查询各分量时使用 [aclrandGetProperty](get_property.md)。

旧版接口使用 `size_t*`。升级时请同步更新头文件和动态库，将接收变量改为 `int` 并重新编译调用方。新头文件搭配旧库可能导致越界写入。

## 示例

以下代码需包含 `cann_ops_rand.h`。

```c
int version = 0;
aclrandStatus_t status = aclrandGetVersion(&version);
```
