# Environment Deployment

Before you perform [operator invocation](../invocation/quick_op_invocation.md) or [operator development](../develop/aicore_develop_guide.md) based on this project, complete the basic environment setup by following the steps below.

## Prerequisites

Before you use this project, ensure that the following basic dependencies, NPU driver, and firmware have been installed.

1. **Installing dependencies**

   The dependencies used for compiling the source code of this project are as follows. Pay attention to the version requirements.

   - python >= 3.7.0, < 3.10
   - gcc >= 7.3.0
   - cmake >= 3.16.0
   - pigz (optional. Installing it improves the packaging speed. The recommended version is >= 2.4)
   - dos2unix
   - gawk
   - make

   You can install the preceding dependency packages by using install\_deps.sh in the project root directory. The command is as follows. If your operating system is not supported, refer to this file and adapt it yourself.

   ```bash
   bash install_deps.sh
   ```

2. **Installing the driver and firmware (runtime dependencies)**

   To run operators, you must install the driver and firmware. If you only compile operators, skip this step.

   Click [Download Link](https://www.hiascend.com/hardware/firmware-drivers/community). Based on the actual product model and environment architecture, obtain the corresponding `Ascend-hdk-<chip_type>-npu-driver_<version>_linux-<arch>.run` and `Ascend-hdk-<chip_type>-npu-firmware_<version>.run` packages.

   For installation instructions, see the [CANN Software Installation Guide](https://www.hiascend.com/document/redirect/CannCommunityInstWizard).

## Environment Preparation (Choose One)

The first step of operator development is to prepare an environment that contains CANN and the prerequisites of the operator repository. Using a Docker image is the most efficient way.

### Using Docker Deployment

   > **Description:**
   >
   > - This deployment mode applies to Ascend 950 products.
   > - The image file is large, so the download takes some time. Wait patiently.

#### Downloading the Image

   1. Log in to the host machine as the root user. Ensure that Docker Engine (version 1.11.2 or later) has been installed on the host machine.
   2. Pull the image that has the CANN package and the dependencies required by `ops-rand` pre-integrated from the Ascend image repository. The commands are as follows. Select one based on the actual architecture:

   ```bash
   # Example: Pull the CANN development image for the ARM architecture
   docker pull --platform=arm64 swr.cn-south-1.myhuaweicloud.com/ascendhub/cann:9.0.0-950-ubuntu22.04-py3.10-ops
   # Example: Pull the CANN development image for the X86 architecture
   docker pull --platform=amd64 swr.cn-south-1.myhuaweicloud.com/ascendhub/cann:9.0.0-950-ubuntu22.04-py3.10-ops
   ```

#### Running Docker

After you pull the image, start the container with specific parameters so that the Ascend device of the host can be accessed in the container.

```bash
docker run --name cann_container --device /dev/davinci0 --device /dev/davinci_manager --device /dev/devmm_svm --device /dev/hisi_hdc -v /usr/local/dcmi:/usr/local/dcmi -v /usr/local/bin/npu-smi:/usr/local/bin/npu-smi -v /usr/local/Ascend/driver/lib64/:/usr/local/Ascend/driver/lib64/ -v /usr/local/Ascend/driver/version.info:/usr/local/Ascend/driver/version.info -v /etc/ascend_install.info:/etc/ascend_install.info -it swr.cn-south-1.myhuaweicloud.com/ascendhub/cann:9.0.0-950-ubuntu22.04-py3.10-ops bash
```

| Parameter | Description | Precautions |
| :--- | :--- | :--- |
| `--name cann_container` | Specifies a name for the container for easy management. | The name can be customized. |
| `--device /dev/davinci0` | Core parameter: maps the NPU device cards of the host machine to the container. Multiple NPU device cards can be mapped. | You must adjust this parameter based on the actual situation: `davinci0` corresponds to NPU card 0 in the system. Run the `npu-smi info` command on the host machine first, and change this number based on the device numbers displayed in the output (such as `NPU 0` and `NPU 1`). |
| `--device /dev/davinci_manager` | Maps the NPU device management API. | |
| `--device /dev/devmm_svm` | Maps the device memory management API. | |
| `--device /dev/hisi_hdc` | Maps the communication API between the host and the device. | |
| `-v /usr/local/dcmi:/usr/local/dcmi` | Mounts the tools and libraries related to the device container management API (DCMI). | |
| `-v /usr/local/bin/npu-smi:/usr/local/bin/npu-smi` | Mounts the `npu-smi` tool. | This allows you to run this command directly in the container to query the NPU status and performance information. |
| `-v /usr/local/Ascend/driver/lib64/:/usr/local/Ascend/driver/lib64/` | Key mount: maps the NPU driver library of the host machine to the container. | |
| `-v /usr/local/Ascend/driver/version.info:/usr/local/Ascend/driver/version.info` | Mounts the driver version information file. | |
| `-v /etc/ascend_install.info:/etc/ascend_install.info` | Mounts the CANN software installation information file. | |
| `-it` | Combination of `-i` (interactive) and `-t` (allocating a pseudo-terminal). | |
| Image name | Specifies the Docker image to run. | Ensure that the image name and tag are exactly the same as those of the image you pulled through `docker pull`. |
| `bash` | Command executed immediately after the container starts. | |

### Manually Installing CANN Packages

1. **Installing the community CANN toolkit package**

    Obtain the corresponding `Ascend-cann-toolkit_${cann_version}_linux-${arch}.run` package based on the actual product model and environment architecture.

    For Ascend 950 products: Click [Download Link](https://ascend.devcloud.huaweicloud.com/artifactory/cann-run-mirror/software/master/), select the version with the latest date, and download the corresponding package based on the product model and environment architecture.

    ```bash
    # Ensure that the package has execute permission.
    chmod +x Ascend-cann-toolkit_${cann_version}_linux-${arch}.run
    # Installation command.
    ./Ascend-cann-toolkit_${cann_version}_linux-${arch}.run --install --force --install-path=${install_path}
    ```

    - \$\{cann\_version\}: CANN package version number.
    - \$\{arch\}: CPU architecture, for example aarch64 and x86_64.
    - \$\{install\_path\}: specified installation path. By default, the package is installed in the `/usr/local/Ascend` directory.

2. **Installing the community CANN ops package (runtime dependency)**

    To run operators, you must install this package. If you only compile operators, skip this step.

    Obtain the corresponding `Ascend-cann-${soc_name}-ops_${cann_version}_linux-${arch}.run` package based on the actual product model and environment architecture.

    For Ascend 950 products: Click [Download Link](https://ascend.devcloud.huaweicloud.com/artifactory/cann-run-mirror/software/master/), select the version with the latest date, and download the corresponding package based on the product model and environment architecture.

    ```bash
    # Ensure that the package has execute permission.
    chmod +x Ascend-cann-${soc_name}-ops_${cann_version}_linux-${arch}.run
    # Installation command.
    ./Ascend-cann-${soc_name}-ops_${cann_version}_linux-${arch}.run --install --install-path=${install_path}
    ```

    - \$\{soc\_name\}: NPU model name, that is, the content remaining after "ascend" is removed from \$\{soc\_version\}, for example `950`.
    - \$\{install\_path\}: specified installation path, which must be the same as the toolkit package installation path. By default, the package is installed in the `/usr/local/Ascend` directory.

## Environment Verification

After you install the CANN packages or enter the container, verify that the environment and driver are normal.

- **Checking the NPU device**:

    ```bash
    # Run npu-smi. If the device information is displayed correctly, the driver is normal.
    npu-smi info
    ```

* **Checking the CANN installation**:

    ```bash
    # View the CANN Toolkit version information.
    cat /usr/local/Ascend/ascend-toolkit/latest/opp/version.info
    ```

## Environment Variable Configuration

Select the appropriate command based on the actual scenario.

```bash
# Installation in the default path, using the root user as an example (for a non-root user, replace /usr/local with ${HOME})
source /usr/local/Ascend/cann/set_env.sh
# Installation in a specified path
# source ${install_path}/cann/set_env.sh
```

## Source Code Download

```bash
# Download the project source code, using the master branch as an example.
git clone https://gitcode.com/cann/ops-rand.git
# Install the dependencies listed in requirements.txt in the root directory.
pip3 install -r requirements.txt
```
