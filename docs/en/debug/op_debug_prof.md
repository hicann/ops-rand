# Operator Debugging and Tuning

This document describes common operator debugging methods in the ops-rand project.

## Overview

During operator development, you may encounter the following problems:

- The operator functions abnormally, and the output is incorrect
- The operator performance does not meet the standard and needs to be optimized
- An error is reported during operator running

To address these problems, this document provides the following debugging methods:

- [Log debugging](#log-debugging): locating problems through logs

Performance tuning methods are not yet included.

## Log Debugging

### Compilation Logs

Use the `-v` parameter to view detailed compilation output:

```bash
bash build.sh -v --run
```

### Runtime Logs

CANN provides multiple log levels, which can be configured through environment variables:

```bash
# Set the log level.
export ASCEND_GLOBAL_LOG_LEVEL=3  # 0-debug, 1-info, 2-warning, 3-error

# Set the log path.
export ASCEND_GLOBAL_EVENT_ENABLE=0
```

### Troubleshooting Common Errors

| Error Message | Possible Cause | Solution |
| :--- | :--- | :--- |
| `Out of memory` | Insufficient memory | Reduce the tile size or increase the workspace |
| `Invalid tiling parameters` | Incorrect Tiling parameters | Check the TilingData structure definition |
| `Kernel launch failed` | Kernel launch failure | Check the kernel function definition and parameters |
