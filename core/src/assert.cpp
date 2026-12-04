// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include "assert.hpp"

loom_assert_callback_t callback;

LOOM_CORE_ABI void LoomInitAssert(LoomAssertInit* AssertInit) { callback = AssertInit->callback; }
LOOM_CORE_ABI void LoomAssert(LoomAssertInfo* AssertInfo) { callback(AssertInfo); }