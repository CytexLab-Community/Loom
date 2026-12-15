// Copyright (c) 2026, CytexLab Community

#include "CytexLab/Loom/Stack.hpp"

using namespace CytexLab::Loom;

MStackFrame stack[CYTEXLAB_LOOM_CORE_STACK_SIZE + 1];
UINT64 off;

ABI_CYTEXLAB_LOOM_CORE constexpr UINT64 CytexLab::Loom::LoomGetStackSize() { return CYTEXLAB_LOOM_CORE_STACK_SIZE; }

ABI_CYTEXLAB_LOOM_CORE void CytexLab::Loom::LoomInitStack()
{
  for (UINT64 i = 0; i < CYTEXLAB_LOOM_CORE_STACK_SIZE; i++)
  {
    stack[i] = {nullptr, nullptr, nullptr, 0};
  }
  off = 0;
}

ABI_CYTEXLAB_LOOM_CORE void CytexLab::Loom::LoomStackPush(MStackFrame Frame)
{
  if (off == CYTEXLAB_LOOM_CORE_STACK_SIZE)
  {
    stack[off] = Frame;
    // TODO: Сделать бросок исключения
  }

  stack[off++] = Frame;
}

ABI_CYTEXLAB_LOOM_CORE void CytexLab::Loom::LoomStackPop()
{
  if (off == 0)
  {
    // TODO: Сделать бросок исключения
  }

  off--;
}

ABI_CYTEXLAB_LOOM_CORE void CytexLab::Loom::LoomStackCapture(MStackCapture& Capture)
{
  Capture.Count = off;

  for (UINT64 i = 0; i < off; i++)
  {
    Capture.Pointer[i] = stack[i];
  }
}