# build.sh Parameters

This document describes the functions and parameters of the `build.sh` script in the ops-rand project.

## Function Overview

`build.sh` is the build script of the ops-rand project and provides the following functions:

- Compiling operator source code
- Running test cases
- Generating an installation package (RUN file)
- Supporting compilation of specified operators
- Supporting multi-threaded compilation

## Usage

```bash
bash build.sh [OPTIONS]
```

## Parameters

| Parameter | Description | Default Value |
| :--- | :--- | :--- |
| `--ops=NAME` | Compiles the specified operators. Separate multiple operators with commas (,) | all (compiling all operators) |
| `--soc=VERSION` | Target SoC version | ascend950 |
| `--build-type=TYPE` | Build type: Release (release version) or Debug (debug version) | Release |
| `--run` | Runs test cases after compilation | OFF |
| `--pkg` | Generates an installation package (RUN file) | OFF |
| `-j[N]` | Number of parallel compilation threads | nproc (number of CPU cores) |
| `-v, --verbose` | Displays detailed compilation output | Disabled |
| `-h, --help` | Displays help information | - |

## Supported SoC Versions

| SoC Version | Corresponding Product |
| :--- | :--- |
| ascend950 | Ascend 950PR / Ascend 950DT |

## Command Examples

### Basic Compilation

```bash
# Compile all operators.
bash build.sh

# Compile and run tests.
bash build.sh --run
```

### Compiling Specified Operators

```bash
# Compile a specified operator.
bash build.sh --ops=stateless_random_uniform_v2

# Compile multiple operators (example).
bash build.sh --ops=stateless_random_uniform_v2,other_op

# Compile a specified operator and run tests.
bash build.sh --ops=stateless_random_uniform_v2 --run
```

### Generating an Installation Package

```bash
# Generate the ops-rand installation package.
bash build.sh --pkg --soc=ascend950

# Compile with multiple threads and generate an installation package.
bash build.sh --pkg --soc=ascend950 -j16
```

### Debug Mode

```bash
# Compile in Debug mode.
bash build.sh --build-type=Debug

# Display detailed output.
bash build.sh -v --run
```

### Combined Usage

```bash
# Compile a specified operator in Debug mode, run tests, and display detailed output.
bash build.sh --ops=stateless_random_uniform_v2 --build-type=Debug --run -v

# Compile an installation package with multiple threads.
bash build.sh --pkg --soc=ascend950 -j16 -v
```

## Compilation Output

After the compilation is successful, the output directory structure is as follows:

```text
build/                           # Directory of intermediate compilation files
build_out/                       # Compilation output directory
└── cann-950-ops-rand_*.run      # Installation package (generated when --pkg is used)
```

## FAQs

### Compilation Failure: bisheng Compiler Not Found

**Cause**: The bisheng compiler is not installed or is not configured in the PATH environment variable.

**Solution**:

```bash
# Check whether bisheng is installed.
bisheng --version

# If bisheng is not installed, refer to the environment deployment document to install the CANN toolkit package.
```

### Compilation Failure: ASCEND_HOME_PATH Not Found

**Cause**: CANN environment variables are not configured.

**Solution**:

```bash
# Configure environment variables.
source /usr/local/Ascend/cann/set_env.sh
```

### Test Running Failure

**Cause**: Running dependencies may be missing, or the NPU device is not correctly configured.

**Solution**:

```bash
# Check the NPU device.
npu-smi info

# Check the CANN environment.
cat /usr/local/Ascend/ascend-toolkit/latest/opp/version.info
```
