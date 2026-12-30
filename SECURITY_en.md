# Security Statement

## Running User Recommendations

For security reasons, you are not advised to run any command as an administrator account such as root. Follow the principle of least privilege.

## File Permission Control

- You are advised to set the umask value of the running system to 0027 or higher on the host (including the host machine) and in containers. This ensures that the default maximum permission of a new directory is 750 and that of a new file is 640.
- You are advised to take permission control and other security measures for sensitive content, such as personal privacy data, commercial assets, source files, and various files saved during operator development. For example, control the permissions of the installation directory of this project and the input public data files. For the permissions to be set, refer to [A-Recommended Maximum Permissions for Files (Folders) in Each Scenario](#a-recommended-maximum-permissions-for-files-folders-in-each-scenario).
- During operator running, operator compilation files may be cached in the `kernel_meta_*` folder in the running directory to speed up subsequent operator invocations. You can control the permissions of the generated files as needed.
- During installation and use, you need to properly control permissions. You are advised to refer to the file permissions in [A-Recommended Maximum Permissions for Files (Folders) in Each Scenario](#a-recommended-maximum-permissions-for-files-folders-in-each-scenario) for configuration.

## Build Security Statement

When you build and install this project from source code, you need to compile it yourself. Some intermediate files are generated during compilation. You are advised to control the permissions of the intermediate files after the compilation is complete to ensure file security.

## Running Security Statement

- You are advised to write operator invocation scripts based on the resource status of the running environment. If an operator invocation script does not match the resource status, errors may occur and the process may exit unexpectedly. For example, the space used by generated input data or benchmark computing results exceeds the memory capacity limit, or the data saved locally by the script exceeds the disk space.
- If an operator runs abnormally, the process exits and an error message is printed. You are advised to locate the specific error cause based on the error message, for example, by setting the operator to run synchronously or by checking log files.
- When an operator is invoked through [PyTorch](https://gitee.com/ascend/pytorch), running errors may occur due to version mismatch. For details, see the [PyTorch Security Statement](https://gitee.com/ascend/pytorch#%E5%AE%89%E5%85%A8%E5%A3%B0%E6%98%8E).

## Public Network Address Statement

The public network addresses contained in the code of this project are declared as follows:

|      Type      |                                           Open-source code address                                           |                            File name                             |             Public IP address/public URL address/domain name/email address/compressed file address             |                   Purpose description                    |
| :------------: |:------------------------------------------------------------------------------------------:|:----------------------------------------------------------| :---------------------------------------------------------- |:-----------------------------------------|
|  Dependency  | Not involved  | cmake/third_party/makeself-fetch.cmake | <https://gitcode.com/cann-src-third-party/makeself/releases/download/release-2.5.0-patch1.0/makeself-release-2.5.0-patch1.tar.gz> | Download the makeself source code from gitcode for use as a compilation dependency |
|  Dependency  | Not involved  | cmake/third_party/json.cmake | <https://gitcode.com/cann-src-third-party/json/releases/download/v3.11.3/include.zip> | Download the json source code from gitcode for use as a compilation dependency |
|  Dependency  | Not involved  | cmake/third_party/gtest.cmake | <https://gitcode.com/cann-src-third-party/googletest/releases/download/v1.14.0/googletest-1.14.0.tar.gz> | Download the googletest source code from gitcode for use as a compilation dependency |
|  Dependency  | Not involved  | cmake/third_party/eigen.cmake | <https://gitcode.com/cann-src-third-party/eigen/releases/download/3.4.0/eigen-3.4.0.tar.gz> | Download the eigen source code from gitcode for use as a compilation dependency |

---

## Vulnerability Handling Mechanism

[Vulnerability Management](https://gitcode.com/cann/community/blob/master/security/security.md)

## Appendix

### A-Recommended Maximum Permissions for Files (Folders) in Each Scenario

| Type           | Reference maximum Linux permissions |
| -------------- | ---------------  |
| User home directory                        |   750 (rwxr-x---)            |
| Program files (including script files and library files)       |   550 (r-xr-x---)             |
| Program file directory                      |   550 (r-xr-x---)            |
| Configuration file                          |  640 (rw-r-----)             |
| Configuration file directory                      |   750 (rwxr-x---)            |
| Log file (recording completed or archived)        |  440 (r--r-----)             |
| Log file (being recorded)                |    640 (rw-r-----)           |
| Log file directory                      |   750 (rwxr-x---)            |
| Debug file                         |  640 (rw-r-----)         |
| Debug file directory                     |   750 (rwxr-x---)  |
| Temporary file directory                      |   750 (rwxr-x---)   |
| Maintenance and upgrade file directory                  |   770 (rwxrwx---)    |
| Service data file                      |   640 (rw-r-----)    |
| Service data file directory                  |   750 (rwxr-x---)      |
| Directory of key components, private keys, certificates, and ciphertext files    |  700 (rwx-----)      |
| Key components, private keys, certificates, and encrypted ciphertext        | 600 (rw-------)      |
| Encryption and decryption APIs and scripts            |   500 (r-x------)        |
