// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#pragma once

#include "core_abi.hpp"
#include "types.hpp"

struct LoomAssertInfo
{
  LPCCHAR Message;
  UINT64 Line;
  LPCCHAR Function;
  LPCCHAR File;
  LPCCHAR Module;
};

typedef void (*loom_assert_callback_t)(LoomAssertInfo* AssertInfo);

struct LoomAssertInit
{
  loom_assert_callback_t callback;
};

extern "C"
{
  LOOM_CORE_ABI void LoomInitAssert(LoomAssertInit* AssertInit);
  LOOM_CORE_ABI void LoomAssert(LoomAssertInfo* AssertInfo);
}

#define ASSERT(msg)                                                                                                    \
  LoomAssertInfo __assert_info = {msg, __LINE__, P __PRETTY_FUNCTION__, P __FILE__, P LOOM_MODULE};                    \
  LoomAssert(&__assert_info);

#define ASSERT_COND(cond, msg)                                                                                         \
  if (cond)                                                                                                            \
  {                                                                                                                    \
    ASSERT(msg)                                                                                                        \
  }