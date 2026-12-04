// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include "stack.hpp"

static LoomStackFrame* stack[STACK_SIZE];
static UINT64 frames;

LOOM_CORE_ABI void LoomInitStack()
{
  for (UINT64 i = 0; i < STACK_SIZE; i++)
    stack[i] = nullptr;

  frames = 0;
}

LOOM_CORE_ABI void LoomPushStack(LoomStackFrame* FrameInfo)
{
  if (frames == STACK_SIZE)
  {
    // TODO: Здесь будет вызов функции падения ядра
  }

  stack[frames++] = FrameInfo;
}

LOOM_CORE_ABI void LoomPopStack()
{
  if (frames == 0)
  {
    // TODO: Здесь будет вызов функции падения ядра
  }

  frames--;
}

LOOM_CORE_ABI UINT64 LoomGetFramesStack() { return frames; }

LOOM_CORE_ABI LoomStackFrame* LoomGetFrameStack(UINT64 Index)
{
  if (Index >= frames)
  {
    // TODO: Здесь будет вызов функции падения ядра
  }

  return stack[Index];
}