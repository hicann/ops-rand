# Project Directory

> Some directories listed in this chapter are optional. Use the actual deliverables as the standard. In particular, the deliverables of a **single-operator directory** vary in different scenarios.

The complete directory hierarchy of the project is described as follows:

```text
├── cmake                                               # Project build directory
│   └── ...
├── common                                              # Common header files and common code of the project
│   ├── CMakeLists.txt
│   └── inc                                             # Common header file directory
├── docs                                                # Project documentation directory
│   ├── README.md                                       # Document directory index
│   └── zh                                              # Chinese document directory
│       ├── api                                         # ACLRand API reference. Each API corresponds to a document
│       ├── op_list.md                                  # Operator list
│       ├── context                                     # Public document directory
│       ├── invocation                                  # Operator invocation document directory
│       ├── develop                                     # Operator development document directory
│       └── debug                                       # Debugging and tuning document directory
├── include                                             # Header file directory
│   └── cann_ops_rand.h                                 # ops-rand API header file
├── lib                                                 # Generator API implementation directory
│   ├── generator.cpp                                   # Generator API implementation
│   ├── generator.h                                     # Generator internal header file
│   ├── xorwow.cpp                                      # XORWOW state initialization and host-side random number generation
│   └── tests                                           # API test case directory
├── scripts                                             # Script directory, containing configuration files related to custom operators and Kernel building
│   └── ...
├── src                                                 # Source code directory
│   ├── CMakeLists.txt                                  # Operator build entry
│   ├── common                                          # Common operator code
│   │   ├── xorwow_uniform.cpp                          # Device-side implementation of XORWOW uniform random number generation
│   │   └── ...
│   ├── internal                                        # Internal implementation header files
│   │   ├── xorwow.h                                    # XORWOW state and computing functions shared by the host side and the device side
│   │   └── ops_impl.h                                  # Operator declaration header file
│   └── stateless_random_uniform_v2                    # Stateless uniform random number operator
│       └── ...
├── tests                                               # Project-level test directory (optional)
├── third_party                                         # Third-party dependency directory
│   └── ...
├── CMakeLists.txt                                      # Entry CMakeLists file of the project
├── CONTRIBUTING.md                                     # Project contributing guide file
├── LICENSE                                             # Open-source license information of the project
├── OAT.xml                                             # Configuration script used by the code repository tool to check whether the License is compliant
├── README.md                                           # Overall project description document
├── QUICKSTART.md                                       # Quick start guide
├── SECURITY.md                                         # Project security statement file
├── build.sh                                            # Project build script
├── classify_rule.yaml                                  # Component division information
├── install_deps.sh                                     # Project dependency installation script
├── requirements.txt                                    # Third-party dependency packages of the project
└── version.cmake                                       # Project version information
```

## Directory Description

### Core Directories

| Directory/File | Description |
| :--- | :--- |
| `src/` | Operator source code directory, containing the implementation code of all operators |
| `src/stateless_random_uniform_v2/` | Directory of the stateless uniform random number operator |
| `src/common/` | Common operator code, containing general tool functions and data structures |
| `src/internal/` | Internal implementation header files that encapsulate operator declarations |
| `lib/` | Generator API implementation directory |
| `include/` | API header file directory |
| `cmake/` | CMake build configuration file |

### Document Directories

| Directory/File | Description |
| :--- | :--- |
| `docs/` | Project documentation directory |
| `docs/zh/` | Chinese document directory |
| `docs/zh/context/` | Public documents, such as environment deployment and directory description |
| `docs/zh/api/` | API description and invocation examples. See [ACLRand API Index](../implementation.md) |
| `docs/zh/invocation/` | Documents related to operator invocation |
| `docs/zh/develop/` | Documents related to operator development |
| `docs/zh/debug/` | Documents related to debugging and tuning |

### Build-Related Files

| File | Description |
| :--- | :--- |
| `build.sh` | Project build script, supporting multiple compilation options |
| `CMakeLists.txt` | CMake configuration file |
| `install_deps.sh` | Dependency installation script |
| `requirements.txt` | Python dependency package list |

## Operator Directory Structure

The typical structure of each operator directory (for example, `src/stateless_random_uniform_v2/`) is as follows:

```text
${op_name}/                              # Lowercase underscore form of the operator name
├── CMakeLists.txt                       # Operator build configuration file
├── ${op_name}.cpp                       # Kernel entry file, containing the main function and scheduling logic
├── arch35/                              # Ascend950-specific implementation
│   └── ${op_name}.h                     # Kernel implementation header file
└── tests/                               # Test case directory (optional)
    └── ${op_name}_test.cpp              # Operator test case
```

> **Description**:
>
> - The naming convention of a test file is `${op_name}_test.cpp` (for example, `stateless_random_uniform_v2_test.cpp`)
> - The `tests/` directory may not contain an independent `CMakeLists.txt`. The test build configuration is usually in the `CMakeLists.txt` of the operator directory
> - The deliverables may vary for different operators. Use the actual directory as the standard
