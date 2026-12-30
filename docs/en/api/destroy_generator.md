# aclrandDestroyGenerator

## Description

Destroys a random number generator. You can pass the device-side generator handle returned by [aclrandCreateGenerator](create_generator.md) or the host-side generator handle returned by [aclrandCreateGeneratorHost](create_generator_host.md). The caller still needs to release the output buffers and streams that it manages.

## Prototype

```c
aclrandStatus_t aclrandDestroyGenerator(aclrandGenerator_t generator);
```

## Parameters and Return Value

`generator` is a valid generator handle. If a null handle is passed, `ACLRAND_STATUS_NOT_INITIALIZED` is returned. If the destruction succeeds, `ACLRAND_STATUS_SUCCESS` is returned, and the original handle and its copies become invalid. Do not destroy the generator again. The API receives the handle by value. After the destruction succeeds, the caller should set the original variable to null.

## Examples

The following code requires `cann_ops_rand.h` to be included.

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
