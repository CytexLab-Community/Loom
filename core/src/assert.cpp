#include "assert.hpp"

loom_assert_callback_t callback;

LOOM_CORE_ABI void LoomInitAssert(LoomAssertInit* AssertInit) { callback = AssertInit->callback; }
LOOM_CORE_ABI void LoomAssert(LoomAssertInfo* AssertInfo) { callback(AssertInfo); }