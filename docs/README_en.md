# Project Documentation

English | [简体中文](./README.md)

## Directory Description

The key directory structure is as follows:

```text
├── context                            # Public directory, storing documents such as basic concepts, project directory description, and build parameter description
│   ├── dir_structure.md
│   ├── build.md
│   └── ...
├── debug                              # Operator debugging and tuning document directory
│   ├── op_debug_prof.md
│   ├── ...
├── develop                            # Operator development document directory (including the AI Core and AI CPU operator development guides)
│   ├── aicore_develop_guide.md
│   └── ...
├── implementation.md                 # API implementation status (list of APIs implemented in each phase)
├── invocation                         # Operator invocation document directory (including aclnn invocation and graph mode invocation)
│   ├── quick_op_invocation.md
│   ├── ...
├── op_list.md                         # Complete operator list
└── README.md
```

## Document Description

To help you quickly get familiar with this project, you can obtain the corresponding documents as needed. The documents include:

| Document                                               | Description                                                         |
| -------------------------------------------------- | ------------------------------------------------------------ |
| [Operator List](en/op_list.md)                          | Describes all operators included in the project.                                 |
| [Environment Deployment](en/context/quick_install.md)            | Describes the basic environment setup of the project, including how to obtain and install software packages and third-party dependencies. |
| [Operator Development Guide](en/develop/aicore_develop_guide.md) | Describes the operator development process, including operator prototype definition, Tiling implementation, and Kernel implementation. |
| [API Implementation Status](en/implementation.md)                | Describes the list of implemented aclrand APIs in the current version and the plan for subsequent phases.      |
| [Operator Debugging and Tuning](en/debug/op_debug_prof.md)          | Describes common operator debugging and tuning methods.                               |

## Appendix

| Document                                | Description                                                         |
| ----------------------------------- | ------------------------------------------------------------ |
| [Project Directory](en/context/dir_structure.md) | Describes the complete directory structure of the project and the function of each directory and file. |
| [build Parameters](en/context/build.md)   | Describes the functions and specific parameters of the build.sh script in the project.                       |
