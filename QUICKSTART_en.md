# Operator Development Quick Start: Based on the ops-rand Repository

This guide helps you quickly get started with CANN and the `ops-rand` operator repository. It describes how to install the environment, compile and deploy the package, and run operators in the simplest way.

## I. Environment Installation

### Scenario with an environment: Docker installation

The Docker installation environment uses Atlas A2 products (910B) as an example.
**Prerequisites**:

* **Docker environment**: Docker Engine (version 1.11.2 or later) has been installed on the host machine.
* **Driver and firmware**: The [driver and firmware](https://www.hiascend.com/hardware/firmware-drivers/community?product=1&model=30&cann=8.0.RC3.alpha002&driver=1.0.26.alpha) of Ascend HDK 24.1.0 or later has been installed on the host machine for the Ascend NPU. For installation instructions, see the [CANN Software Installation Guide](https://www.hiascend.com/document/detail/zh/CANNCommunityEdition/850alpha002/softwareinst/instg/instg_0005.html?Mode=PmIns&OS=openEuler&Software=cannToolKit).
    > **Note**: Run `npu-smi info` to check the driver and firmware versions.

#### Downloading the Image

Pull the image that has the CANN package and the dependencies required by `ops-rand` pre-integrated.

* **Procedure**:
    1. Log in to the host machine as the root user.
    2. Run the pull command (select the command based on your host machine architecture):
        * ARM architecture:

        ```bash
        docker pull --platform=arm64 swr.cn-south-1.myhuaweicloud.com/ascendhub/cann:8.5.0-910b-ubuntu22.04-py3.10-ops
        ```

        * X86 architecture:

        ```bash
        docker pull --platform=amd64 swr.cn-south-1.myhuaweicloud.com/ascendhub/cann:8.5.0-910b-ubuntu22.04-py3.10-ops
        ```

        > **Note**: With a normal network speed, the image download takes about 5 to 10 minutes.

#### Running Docker

Run Docker by using the following command:

```bash
docker run --name cann_container --device /dev/davinci0 --device /dev/davinci_manager --device /dev/devmm_svm --device /dev/hisi_hdc -v /usr/local/dcmi:/usr/local/dcmi -v /usr/local/bin/npu-smi:/usr/local/bin/npu-smi -v /usr/local/Ascend/driver/lib64/:/usr/local/Ascend/driver/lib64/ -v /usr/local/Ascend/driver/version.info:/usr/local/Ascend/driver/version.info -v /etc/ascend_install.info:/etc/ascend_install.info -it swr.cn-south-1.myhuaweicloud.com/ascendhub/cann:8.5.0-910b-ubuntu22.04-py3.10-ops bash
```

#### Checking the Environment

After you enter the container, verify that the environment and driver are normal.

* **Checking the NPU device**:

    ```bash
    npu-smi info
    ```

* **Checking the CANN installation**:

    ```bash
    cat /usr/local/Ascend/ascend-toolkit/latest/opp/version.info
    ```

### Scenario without an environment: WebIDE development (under construction)

For users without an environment, the WebIDE development mode is provided. This mode is currently under construction.

## II. Compilation and Deployment

### Pulling the ops-rand Repository Code

```bash
git clone https://gitcode.com/cann/ops-rand.git
cd ops-rand
```

### Compiling the ops-rand Operator Package

```bash
bash build.sh --pkg --soc=ascend950
```

If the following information is displayed, the compilation is successful.

```bash
Self-extractable archive "cann-950-ops-rand_9.0.0_linux-x86_64.run" successfully created.
Build package success: build_out/cann-950-ops-rand_9.0.0_linux-x86_64.run
```

After the compilation is successful, the run package is stored in the build_out directory of the project root directory.

### Installing the ops-rand Operator Package

```bash
./build_out/cann-${soc_name}-ops-rand_${cann_version}_linux-${arch}.run --full --install-path=${install_path}
```

* ${soc_name}: NPU model name, for example `950`.
* ${cann_version}: CANN version number, for example `9.0.0`.
* ${arch}: CPU architecture, for example `aarch64` and `x86_64`.
* ${install_path}: specified installation path, which must be the same as the toolkit package installation path. The default installation path is the `/usr/local/Ascend` directory.

ops-rand is installed in the `${install_path}/cann` path.

### Configuring Environment Variables

```bash
# Example of the default installation path.
source /usr/local/Ascend/cann/set_env.sh
```

* If a custom `${install_path}` is specified during installation, replace the preceding path with `${install_path}/cann/set_env.sh`.

### Running Tests

```bash
bash build.sh --run
```

## III. More Help

* [CANN Development Documentation](https://www.hiascend.com/document)
* [Ascend C API Reference](https://hiascend.com/document/redirect/CannCommunityAscendCApi)
