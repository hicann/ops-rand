/**
 * Copyright (c) 2026 Huawei Technologies Co., Ltd.
 * This program is free software, you can redistribute it and/or modify it under the terms and conditions of
 * CANN Open Software License Agreement Version 2.0 (the "License").
 * Please refer to the License for details. You may not use this file except in compliance with the License.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
 * INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
 * See LICENSE in the root of the software repository for the full text of the License.
 */

/*!
 * \file generator.h
 * \brief 随机数生成器 API 定义
 */

#pragma once

#include <cstddef>
#include <cstdint>

#include <acl/acl_rt.h>

#include "cann_ops_rand.h"

namespace opsrand {

struct Generator {
    uint64_t seed;
    int rng_type;
    uint64_t offsetLow;
    uint64_t offsetHigh;
    // XORWOW keeps its initial offset in offsetLow and counts generated elements separately.
    uint64_t xorwowConsumed;
    aclrtStream stream_id;
    bool host;
};

} // namespace opsrand
