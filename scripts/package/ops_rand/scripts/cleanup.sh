#!/bin/sh
# ----------------------------------------------------------------------------
# Copyright (c) 2026 Huawei Technologies Co., Ltd.
# This program is free software, you can redistribute it and/or modify it under the terms and conditions of
# CANN Open Software License Agreement Version 2.0 (the "License").
# Please refer to the License for details. You may not use this file except in compliance with the License.
# THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
# INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
# See LICENSE in the root of the software repository for the full text of the License.
# ----------------------------------------------------------------------------

set -e

# 仅清理安装包临时解压目录：脚本必须位于预期子目录，拒绝空路径与根目录
script_real_path="$(readlink -f "$0" 2>/dev/null || echo "$0")"
suffix="/share/info/ops_rand/script/cleanup.sh"
case "${script_real_path}" in
    *"${suffix}")
        target_dir="${script_real_path%"${suffix}"}"
        ;;
    *)
        echo "[ERROR] cleanup.sh 位置异常，拒绝清理: ${script_real_path}"
        exit 1
        ;;
esac

if [ -z "${target_dir}" ] || [ "${target_dir}" = "/" ]; then
    echo "[ERROR] 目标目录非法，拒绝清理"
    exit 1
fi

chmod -R u+w -- "${target_dir}"
rm -rf -- "${target_dir}"
