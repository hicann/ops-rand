# aclrandGetVersion

## Description

Queries the API version of the currently loaded ops-rand library in a single call. You do not need to create a generator or initialize ACL.

## Prototype

```c
aclrandStatus_t aclrandGetVersion(int* version);
```

## Parameters and Return Value

`version` points to a writable `int` variable on the host side. If the query succeeds, `ACLRAND_STATUS_SUCCESS` is returned. If a null pointer is passed, `ACLRAND_STATUS_INTERNAL_ERROR` is returned.

The version is encoded as `major × 1000 + minor × 100 + patch`, which is the same as the encoding rule of cuRAND. For example, API version 1.0.0 corresponds to 1000, and 1.2.3 corresponds to 1203. The version comes from `ACLRAND_VERSION` at the library build time and is independent of the CANN package version. To query each component separately, use [aclrandGetProperty](get_property.md).

The legacy API uses `size_t*`. When you upgrade, update the header file and dynamic library at the same time, change the receiving variable to `int`, and recompile the caller. A new header file used with an old library may cause out-of-bounds writes.

## Examples

The following code requires `cann_ops_rand.h` to be included.

```c
int version = 0;
aclrandStatus_t status = aclrandGetVersion(&version);
```
