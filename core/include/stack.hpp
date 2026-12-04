// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#pragma once

#include "core_abi.hpp"
#include "types.hpp"

#define STACK_SIZE 150

struct LoomStackFrame
{
  LPCCHAR Function;
  LPCCHAR File;
  LPCCHAR Module;
  UINT64 Line;
};

extern "C"
{
  LOOM_CORE_ABI void LoomInitStack();
  LOOM_CORE_ABI void LoomPushStack(LoomStackFrame* FrameInfo);
  LOOM_CORE_ABI void LoomPopStack();
  LOOM_CORE_ABI UINT64 LoomGetFramesStack();
  LOOM_CORE_ABI LoomStackFrame* LoomGetFrameStack(UINT64 Index);
}

class LoomStackFrameRAII
{
public:
  LoomStackFrameRAII(LoomStackFrame* FrameInfo) { LoomPushStack(FrameInfo); }
  ~LoomStackFrameRAII() { LoomPopStack(); }
};

#define LOOM_STACK()                                                                                                   \
  LoomStackFrame __frame = {P __PRETTY_FUNCTION__, P __FILE__, P LOOM_MODULE, __LINE__};                               \
  LoomStackFrameRAII __frame_raii(&__frame);