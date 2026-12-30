# ops-rand

English | [简体中文](./README.md)

## 🔥Latest News

- [2026/03] The ops-rand repository is released as open source

## 🚀Overview

ops-rand is a random number generation library provided in the [CANN](https://hiascend.com/software/cann) (Compute Architecture for Neural Networks) operator library.

### Key Features

- ✅ **Modular design** - Supports adding operator modules dynamically. Each operator is developed, compiled, and tested independently
- ✅ **Standard CMake build** - Supports cross-platform compilation with a unified build process
- ✅ **Complete test system** - Based on a custom test framework, supports automated testing and timeout control
- ✅ **Convenient packaging** - Generates a .run installation package with one command and supports install/uninstall/upgrade
- ✅ **Version management** - Records installation information and tracks versions, supporting upgrade management
- ✅ **Lightweight and efficient** - Concise architecture design that avoids over-engineering

## 📝 Version Compatibility

The minimum CANN Toolkit version verified on this repository is as follows:

| CANN Version | Release Date | Branch |
| --- | --- | --- |
| [CANN 9.0.0-beta.2](https://www.hiascend.com/developer/download/community/result?module=cann&cann=9.0.0-beta.2) | `2026/03/30` | master |

Select the `.run` installation package that matches your CPU architecture from the directory at the preceding link. The version must not be earlier than that listed in the preceding table.

> **About the Docker image**: The Docker example in [Environment Deployment](docs/en/context/quick_install.md) uses an image with CANN 9.0.0 built in, which is later than the minimum version in the preceding table. The two do not conflict.

The toolkit package file names are in the following format:

- `Ascend-cann-toolkit_${cann_version}_linux-aarch64.run`
- `Ascend-cann-toolkit_${cann_version}_linux-x86_64.run`

1. **Install the community edition of CANN Toolkit**

    ```bash
    # Ensure that the package has execute permission.
    chmod +x Ascend-cann-toolkit_${cann_version}_linux-${arch}.run
    # Installation command.
    ./Ascend-cann-toolkit_${cann_version}_linux-${arch}.run --install --force --install-path=${install_path}
    ```

    - `${cann_version}`: version number of the toolkit package, which must meet the minimum version requirement described above.
    - `${arch}`: CPU architecture, for example `aarch64` and `x86_64`.
    - `${install_path}`: specified installation path. By default, the package is installed in the `/usr/local/Ascend` directory.

2. **Configure environment variables**

   After the installation is complete, run the following command first:

    ```bash
    source ${install_path}/cann/set_env.sh
    ```

   Replace `${install_path}` with the actual toolkit installation directory, for example `/usr/local/Ascend` or `${HOME}/Ascend`.

## ⚡️ Quick Start

### Compilation and Testing

For details about the build.sh parameters, refer to [build.sh Parameters](docs/en/context/build.md).

```bash
# Compile all operators (8 threads by default).
./build.sh

# Compile a specified operator.
./build.sh --ops=stateless_random_uniform_v2

# Compile and run tests.
./build.sh --run

# Compile and package the build into a .run file (--soc is required for packaging).
./build.sh --pkg --soc=ascend950

# View complete help information.
./build.sh --help
```

### Installation

The installation package file name is in the format `cann-950-ops-rand_${package_version}_linux-${arch}.run`, where:

- `${package_version}`: version number of the ops-rand package itself (defined by the `VERSION` field of `set_package` in `version.cmake` in the repository root directory, currently `9.0.0`). **Note: This version number is independent of the verified CANN Toolkit version (for example, `9.0.0-beta.2`) in the "Version Compatibility" section. A difference between the two is normal.**
- `${arch}`: CPU architecture, for example `aarch64` and `x86_64`.

Exactly one of the operation type parameters `--full` (full installation), `--upgrade` (upgrade), and `--uninstall` (uninstall) must be specified. If none is specified, the package reports `only support one type: full/upgrade/uninstall` and exits.

```bash
# Standard installation (root permissions required).
sudo ./cann-950-ops-rand_${package_version}_linux-${arch}.run --full

# View package information.
./cann-950-ops-rand_${package_version}_linux-${arch}.run --help

# Install to a custom path.
sudo ./cann-950-ops-rand_${package_version}_linux-${arch}.run --full --install-path=/opt/ascend

# Uninstall.
sudo ./cann-950-ops-rand_${package_version}_linux-${arch}.run --uninstall

# Upgrade.
sudo ./cann-950-ops-rand_${package_version}_linux-${arch}.run --upgrade
```

## 📖 Project Description

### Supported Operators

The currently supported operators are as follows:

| Operator Name | Description | Status |
|---------|------|------|
| [StatelessRandomUniformV2](src/stateless_random_uniform_v2/) | Generates stateless uniformly distributed random numbers. Results are reproducible for a given seed | ✅ Implemented |

More operators are under continuous development...

### SoC Support Matrix

| SoC Model | SOC_VERSION | Support Status |
| --------- | ------------- | --------- |
| Ascend950 | ascend950dt_9595 | ✅ Supported by default |
| Ascend910B | ascend910b3 | ❌ Not yet supported |
| Ascend910_93 | ascend910_93 | ❌ Not yet supported |
| Ascend910 | ascend910 | ❌ Not yet supported |
| Ascend310P | ascend310p | ❌ Not yet supported |
| Ascend310B | ascend310b | ❌ Not yet supported |

## 🔍Directory Structure

The key directories are as follows. For a detailed directory description, see [Project Directory](./docs/en/context/dir_structure.md).

```text
├── cmake                          # Project build directory
├── docs                           # Project documentation
├── include                        # Header file directory
├── lib                            # Generator API implementation code
├── src                            # Source code directory
│   ├── stateless_random_uniform_v2 # Stateless uniform random number operator
│   ├── common                     # Common operator code
│   ├── internal                   # Internal implementation header files
│   └── CMakeLists.txt             # Operator build configuration file
├── scripts                        # Script directory, containing configuration files related to custom operators and kernel building
├── tests                          # Test project directory
├── CMakeLists.txt
├── README.md
├── build.sh                       # Project build script
├── install_deps.sh                # Dependency installation script
└── requirements.txt               # Third-party dependency packages required by the project
```

## 📖Learning Tutorials

If you have **completed the Quick Start** and have a basic understanding of this project, and you want to **explore and experience the project in depth**, refer to the following documents.

These documents provide diverse scenario descriptions and more comprehensive operation guidance, helping you apply the project to various AI service scenarios.

1. [Operator Invocation](docs/en/invocation/quick_op_invocation.md): a guide to compiling, deploying, and invoking operators. It provides methods for building operator packages and running operators in multiple ways, including running operator samples and unit tests (UT).
2. [Operator Development](docs/en/develop/aicore_develop_guide.md): a guide to developing new operators based on this project. It provides guidance on creating an operator project and implementing core deliverables such as Tiling and Kernel.
3. [Operator Debugging and Tuning](docs/en/debug/op_debug_prof.md): provides common operator debugging and tuning methods, such as DumpTensor, msProf, and Simulator.
4. [ACLRand API Index](docs/en/implementation.md), introduces the implemented APIs, their functions, and invocation examples.

## 💬Related Information

- [Contributing Guide](CONTRIBUTING_en.md)
- [Security Statement](SECURITY_en.md)
- [License](LICENSE)
- [Affiliated SIG](https://gitcode.com/cann/community/tree/master/CANN/sigs/ops-basic)

## 🤝Contact Us

The functions and documentation of this project are being continuously updated and improved. You are welcome to follow the latest version.

- **Issue feedback**: Submit issues through GitCode [Issues](https://gitcode.com/cann/ops-rand/issues)
- **Community interaction**: Participate in discussions through GitCode [Discussions](https://gitcode.com/cann/ops-rand/discussions)
- **Technical columns**: Read technical articles through GitCode [Wiki](https://gitcode.com/cann/ops-rand/wiki)
