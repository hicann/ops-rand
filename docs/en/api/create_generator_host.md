# aclrandCreateGeneratorHost

## Description

Creates a host-side random number generator. You do not need to call `aclInit`, set a device, or create a stream. When you call `aclrandGenerateUniform`, the host CPU synchronously generates random numbers and writes the results to a host-side array. No device task is submitted.

## Prototype

```c
aclrandStatus_t aclrandCreateGeneratorHost(aclrandGenerator_t* generator, aclrandRngType_t rng_type);
```

## Parameters and Constraints

- `generator` receives the new handle, and `rng_type` specifies the generator type. The supported generator types at creation, parameter checks, and return values are the same as those of [aclrandCreateGenerator](create_generator.md).
- `ACLRAND_RNG_PSEUDO_DEFAULT` and `ACLRAND_RNG_PSEUDO_XORWOW` both use XORWOW, which is the same as the default pseudo-random generator of cuRAND.
- The host-side and device-side Philox generators use different offset units, so the generated sequences may differ. To reproduce the legacy device-side default sequence, call [aclrandCreateGenerator](create_generator.md) and explicitly specify `ACLRAND_RNG_PSEUDO_PHILOX4_32_10`. Keep the seed, offset, and number of random numbers generated each time the same as those of the original call.
- The initial seed and offset of a host-side random number generator are both 0. The offset is measured in individual output values and advances by `n` after `n` values are generated. The value range of the FP32 uniform distribution is (0, 1]. The device-side XORWOW also advances the offset in individual output values.
- After use, call [aclrandDestroyGenerator](destroy_generator.md) to destroy the generator.

## Examples

The following code requires `cann_ops_rand.h` to be included.

```c
aclrandGenerator_t generator = NULL;
float values[8];
aclrandStatus_t status = aclrandCreateGeneratorHost(&generator, ACLRAND_RNG_PSEUDO_DEFAULT);
if (status == ACLRAND_STATUS_SUCCESS) {
    status = aclrandGenerateUniform(generator, values, 8);
    aclrandDestroyGenerator(generator);
}
```
