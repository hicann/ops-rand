# 项目文档

简体中文 | [English](./README_en.md)

## 目录说明

关键目录结构如下：

```text
├── context                            # 公共目录，存放包括基本概念、项目目录介绍、build参数说明等文档
│   ├── dir_structure.md
│   ├── build.md
│   └── ...
├── debug                              # 算子调试调优文档目录
│   ├── op_debug_prof.md
│   ├── ...
├── develop                            # 算子开发文档目录(包括AI Core和AI CPU算子开发指南等)
│   ├── aicore_develop_guide.md
│   └── ...
├── implementation.md                 # API 实现状态（各阶段已实现接口清单）
├── invocation                         # 算子调用文档目录（包括aclnn调用、图模式调用等）
│   ├── quick_op_invocation.md
│   ├── ...
├── op_list.md                         # 全量算子列表
└── README.md
```

## 文档说明

为方便开发者快速熟悉本项目，可按需获取对应文档，文档内容包括：

| 文档                                               | 说明                                                         |
| -------------------------------------------------- | ------------------------------------------------------------ |
| [算子列表](zh/op_list.md)                          | 介绍项目包含的所有算子清单。                                 |
| [环境部署](zh/context/quick_install.md)            | 介绍项目的基础环境搭建，包括软件包和第三方依赖的获取和安装。 |
| [算子开发指南](zh/develop/aicore_develop_guide.md) | 介绍算子具体开发流程，包括算子原型定义、Tiling实现、Kernel实现等。 |
| [API 实现状态](zh/implementation.md)                | 介绍当前版本已实现的 aclrand 接口清单与后续阶段的规划。      |
| [算子调试调优](zh/debug/op_debug_prof.md)          | 介绍常见的算子调试、调优方法。                               |

## 附录

| 文档                                | 说明                                                         |
| ----------------------------------- | ------------------------------------------------------------ |
| [项目目录](zh/context/dir_structure.md) | 介绍项目完整的目录结构和各目录/文件的作用。 |
| [build参数说明](zh/context/build.md)   | 介绍项目中build.sh脚本功能和具体参数。                       |
