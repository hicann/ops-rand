# ops-rand API Implementation Status

## Version Information

- **Current version**: v1.0.0
- **Update date**: 2026-12-25
- **Development phase**: Phase 1 - Generator & Uniform

---

## ✅ Implemented APIs (Phase 1)

### Version Management

- [aclrandGetVersion](api/get_version.md) - Queries the encoded API version number in a single call
- [aclrandGetProperty](api/get_property.md) - Queries the major version number, minor version number, or patch number by property

### Generator Management

- [aclrandCreateGenerator](api/create_generator.md) - Creates a device-side random number generator
- [aclrandCreateGeneratorHost](api/create_generator_host.md) - Creates a host-side random number generator
- [aclrandDestroyGenerator](api/destroy_generator.md) - Destroys a random number generator

### Generator Configuration

- `aclrandSetGeneratorSeed` - Sets the generator seed
- `aclrandSetGeneratorOffset` - Sets the generator offset
- `aclrandSetGeneratorStream` - Sets the ACL stream

### Random Number Generation

- `aclrandGenerateUniform` - Generates uniformly distributed random numbers (FP32)

### Auxiliary Tools

- `aclrandGetErrorString` - Obtains the error string (to be verified)

### Implemented Operators

- **stateless_random_uniform_v2** (stateless uniform distribution) - `src/stateless_random_uniform_v2/`

### Support Scope

- **Generator types**: `ACLRAND_RNG_PSEUDO_DEFAULT` (XORWOW), `ACLRAND_RNG_PSEUDO_XORWOW`, and `ACLRAND_RNG_PSEUDO_PHILOX4_32_10`
- **Data types**: FP32 (`float`)
- **Chip**: Ascend 950

---

## ⏸️ APIs To Be Implemented

### Phase 2 - Distribution Expansion

**Must be implemented**:

- `aclrandGenerateUniformDouble` - Double-precision uniform distribution
- `aclrandGenerateUniformHalf` - Half-precision uniform distribution (FP16)
- `aclrandGenerateNormal` - Single-precision normal distribution
- `aclrandGenerate` - 32-bit raw random numbers

**Important functions**:

- `aclrandGenerateNormalDouble` - Double-precision normal distribution
- `aclrandGenerateNormalHalf` - Half-precision normal distribution
- `aclrandGenerateLogNormal` - Lognormal distribution
- `aclrandGenerateLogNormalDouble` - Double-precision lognormal distribution
- `aclrandGenerateLogNormalHalf` - Half-precision lognormal distribution
- `aclrandGenerateLongLong` - 64-bit raw random numbers

### Phase 3 - Engine Extension

**Must be implemented**:

- `aclrandGeneratePoisson` - Poisson distribution
- `aclrandCreateDiscreteDistribution` - Creates a discrete distribution
- `aclrandDestroyDistribution` - Destroys a discrete distribution
- `aclrandGenerateDiscrete` - Discrete distribution sampling

**Important functions**:

- `aclrandSetQuasiRandomDimensions` - Sets the quasi-random dimensions
- `aclrandGetDirectionVectors32` - Obtains Sobol direction vectors (32-bit)
- `aclrandGetDirectionVectors64` - Obtains Sobol direction vectors (64-bit)

**New generator types**:

- `ACLRAND_RNG_PSEUDO_MRG32K3A`
- `ACLRAND_RNG_PSEUDO_MTGP32`
- `ACLRAND_RNG_PSEUDO_LFSR113`
- `ACLRAND_RNG_PSEUDO_THREEFRY2_32_20`
- `ACLRAND_RNG_QUASI_SOBOL32`
- `ACLRAND_RNG_QUASI_SOBOL64`

### Phase 4 - Advanced Features

**Optional functions**:

- `ops_rand_state_philox4x32_10` - Device API state structure
- `ops_rand_init` - Device API initialization
- `ops_rand_uniform` - Device API uniform distribution
- `ops_rand_uniform4` - Device API batch generation
- `ops_rand_normal` - Device API normal distribution
- `aclrandSetOrdering` - Sets the ordering mode

---

## ⏸️ Data Types To Be Supported

### Must be implemented

- FP16 (`aclFloat16`)
- FP64 (`double`)

### Important functions

- BF16 (`bfloat16`)

### Optional functions

- INT32, UINT32
- INT64, UINT64

---

## 📊 Implementation Progress Statistics

| Category | Implemented | To Be Implemented | Total |
| ------ | -------- | -------- | ------ |
| APIs | 9 | 21 | 30 |
| Generator types | 3 | 8 | 11 |
| Distribution types | 1 | 7 | 8 |
| Data types | 1 | 4 | 5 |
| Operators | 1 | - | - |

**Overall completion**: Phase 1 (Generator & Uniform) ✅

---

## 📝 Development Roadmap

### Phase 1: Generator & Uniform ✅ (Completed)

- [x] Basic architecture setup
- [x] Generator management APIs
- [x] XORWOW default pseudo-random generator
- [x] Philox generator implementation
- [x] Uniform distribution generation (FP32)
- [x] stateless_random_uniform_v2 operator
- [x] Packaging process

### Phase 2: Distribution Expansion (Next Step)

- [ ] Multiple data type support (FP16/FP64)
- [ ] Normal distribution
- [ ] Lognormal distribution
- [ ] Raw random number generation (32/64-bit)
- [ ] Box-Muller transform algorithm

### Phase 3: Engine Extension

- [ ] Poisson distribution
- [ ] Discrete distribution
- [ ] Sobol quasi-random generator
- [ ] MRG32K3A generator

### Phase 4: Advanced Features

- [x] Host-side random number generator (XORWOW and Philox, supporting the FP32 uniform distribution)
- [ ] Device API (AscendC internal invocation)
- [ ] Performance optimization
- [ ] Multi-stream parallel support

---

## 📌 Current Limitations

1. **Data types**: Only FP32 is supported
2. **Distribution types**: Only the Uniform (uniform distribution) is supported
3. **Generators**: XORWOW and Philox4x32_10 are supported. The stateless operator `stateless_random_uniform_v2` still supports only Philox
4. **Operators**: Only stateless_random_uniform_v2 is implemented
5. **Not supported**: normal distribution, Poisson distribution, discrete distribution, and quasi-random sequences

---

## 🔧 Design References

- **API design**: References rocrand/cuRAND
- **Generator algorithms**: XORWOW (default) and Philox4x32_10 (counter mode)
- **Test framework**: Self-developed lightweight test framework

---

**Document maintenance**: Update this document in a timely manner when you implement a new API
