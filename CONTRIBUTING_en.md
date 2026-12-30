# Contributing Guide

This project welcomes you to try it and contribute. Before you contribute to the community, see [cann-community](https://gitcode.com/cann/community) to learn the code of conduct, sign the CLA agreement, and learn the contribution process of the source code repository.

When you prepare the local code and submit a PR, pay attention to the following points:

1. When you submit a PR, carefully fill in information such as the business background, purpose, and solution of the PR according to the PR template.
2. If your change is not a simple bug fix but involves adding a feature, adding an API, adding a configuration parameter, or changing the code process, discuss the solution in an Issue first. This prevents your code from being rejected. If you are not sure whether your change can be classified as a "simple bug fix", you can also discuss the solution by submitting an Issue.

The main contribution scenarios are as follows:

## I. Contributing a New Operator

  If you have a brand-new operator that you want to design and implement on the NPU, you are welcome to propose your ideas and design solution in an Issue. The complete contribution process is as follows:

### 1. Adding an Issue to Create a Requirement

  Create an Issue of the `Requirement|Requirement suggestion` type, and describe the design solution of the new operator in the Issue.
  The Issue must contain the following content:

- **Background information**
- **Value/Function**
- **Design solution**

  In addition, comment `/assign @yourself` in the submitted Issue to claim the task.

### 2. Requirement Review

  The SIG team assigns a Committer to review your submitted Issue and provide suggestions for modification. After you complete the modifications, mention the corresponding Committer in the Issue.

  If the requirement is accepted, SIG members assign you an appropriate operator category path so that you can submit your contributed operator to the corresponding directory.

### 3. Submitting a PR

  The operator deliverables are as follows:

    ```
    src                                                  # Operator source code directory
    ├── ${op_name}                                       # Operator name
    │   ├── ${op_name}.cpp                               # Operator implementation file
    │   └── tests
    │   │   ├── test_${op_name}.py                       # Operator test file
    │   ├── CMakeLists.txt                               # Operator build configuration file
    │   ├── README.md                                    # Operator README document
    ```

  Requirements for merging code into the repository:

- Code deliverables: must include the operator implementation, operator test file, and operator README document (the document must describe the operator contributor, functions, and parameters)
- Whether the CLA is signed
- Whether the PR has been associated with the corresponding Issue
- Whether the code complies with the [C++ Coding Standards](https://gitcode.com/cann/community/blob/master/contributor/coding-standards/C++%20Coding%20standards.md)
- Whether the code passes compilation

### 4. CI Gate

  Trigger the gate of the open-source repository by commenting the `compile` command, and make modifications based on the CI check results. Currently, the CI gate includes the following check items:

- Code compilation
- Static check (if a CodeCheck false alarm is involved, submit it to SIG members for suppression)
- Unit test (UT)
- Smoke test

  After the gate is passed, mention the assigned Committer in the associated Issue.

### 5. Committer Review

  After the review, the Committer provides review comments. After you complete all the modifications, mention the assigned Committer.

### 6. Maintainer review and merging

  After the Committer review is passed, the Committer adds the `/lgtm` label. The Maintainer performs the final review within 1 day. After confirming that there are no issues, the Maintainer adds the `/approve` label to merge the PR.

## II. Operator Bug Fixing

  If you find an operator bug in this project and want to fix it, you are welcome to create an Issue to report and track it.

  You can create an Issue of the `Bug-Report|Bug feedback` type to describe the bug as instructed in [Submitting an Issue/Handling an Issue Task](https://gitcode.com/cann/community#提交Issue处理Issue任务). Then, enter "/assign" or "/assign @yourself" in the comment box to assign the Issue to yourself for processing.

## III. Operator Optimization

  If you have ideas for generalization enhancement or performance optimization of an operator implementation in this project and want to implement these optimizations, you are welcome to contribute to operator optimization.

  You can create an Issue of the `Requirement|Requirement suggestion` type to describe the optimization points and provide your design solution as instructed in [Submitting an Issue/Handling an Issue Task](https://gitcode.com/cann/community#提交Issue处理Issue任务).
  Then, enter "/assign" or "/assign @yourself" in the comment box to assign the Issue to yourself for tracking the optimization.

## IV. Documentation Error Correction

  If you find an error in an operator document description in this project, you are welcome to create an Issue to report and fix it.

  You can create an Issue of the `Documentation|Documentation feedback` type to point out the problems in the corresponding document as instructed in [Submitting an Issue/Handling an Issue Task](https://gitcode.com/cann/community#提交Issue处理Issue任务). Then, enter "/assign" or "/assign @yourself" in the comment box to assign the Issue to yourself to correct the document description.

## V. Helping Resolve Issues Raised by Others

  If you have a suitable solution to a problem encountered by other community members, you are welcome to comment in the Issue to help them solve the problem and jointly improve usability.

  If the Issue requires code modification, you can enter "/assign" or "/assign @yourself" in the Issue comment box to assign the Issue to yourself and help track and resolve the problem.
