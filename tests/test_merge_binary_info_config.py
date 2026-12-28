# -----------------------------------------------------------------------------------------------------------
# Copyright (c) 2026 Huawei Technologies Co., Ltd.
# This program is free software, you can redistribute it and/or modify it under the terms and conditions of
# CANN Open Software License Agreement Version 2.0 (the "License").
# Please refer to the License for details. You may not use this file except in compliance with the License.
# THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND, EITHER EXPRESS OR IMPLIED,
# INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE.
# See LICENSE in the root of the software repository for the full text of the License.
# -----------------------------------------------------------------------------------------------------------


import unittest

from scripts.package.common.py.merge_binary_info_config import update_config


class TestBinaryList(unittest.TestCase):
    def test_missing_and_empty_lists(self):
        entry = {"binaryList": [{"file": "a.o"}]}
        for other in ({}, {"binaryList": []}):
            self.assertEqual(update_config({"X": entry}, {"X": other}), {"X": entry})
            self.assertEqual(update_config({"X": other}, {"X": entry}), {"X": entry})

    def test_invalid_lists(self):
        for value in ({"file": "a.o"}, "a.o", 7, None):
            invalid = {"X": {"binaryList": value}}
            with self.subTest(value=value), self.assertRaisesRegex(ValueError, "binaryList"):
                update_config(invalid, {})
            with self.subTest(value=value), self.assertRaisesRegex(ValueError, "binaryList"):
                update_config({}, invalid)
