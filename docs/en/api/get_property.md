# aclrandGetProperty

## Description

Queries one API version component of the currently loaded ops-rand library at a time. The version source is the same as that of [aclrandGetVersion](get_version.md). You do not need to create a generator or initialize ACL.

## Prototype

```c
aclrandStatus_t aclrandGetProperty(aclrandLibraryPropertyType_t type, int* value);
```

## Parameters and Return Value

`value` points to a writable `int` variable on the host side. `type` specifies one of the following properties.

| Property | Description | Corresponding Build Macro |
| --- | --- | --- |
| `ACLRAND_MAJOR_VERSION` | Major version number | `ACLRAND_VERSION_MAJOR` |
| `ACLRAND_MINOR_VERSION` | Minor version number | `ACLRAND_VERSION_MINOR` |
| `ACLRAND_PATCH_LEVEL` | Patch number | `ACLRAND_VERSION_PATCH` |

On success, the corresponding value is written and `ACLRAND_STATUS_SUCCESS` is returned. An unknown property returns `ACLRAND_STATUS_OUT_OF_RANGE`. If the property is valid but the output address is null, `ACLRAND_STATUS_INTERNAL_ERROR` is returned. If the call fails, nothing is written to the output.

## Examples

The following code requires `cann_ops_rand.h` to be included.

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
