// Copyright (c) 2026, CytexLab Community

#include "CoreABI.hpp"
#include "CytexLab/Loom/Types.hpp"

namespace CytexLab
{
  namespace Loom
  {
    struct MStackFrame
    {
      LPCCHAR Function;
      LPCCHAR File;
      LPCCHAR Module;
      UINT64 Line;
    };

    struct MStackException
    {
      LPCCHAR Message;
      LPCCHAR Function;
      LPCCHAR File;
      LPCCHAR Module;
      UINT64 Line;
    };

    struct MStackCapture
    {
      MStackFrame* Pointer;
      UINT64 Count;
    };

    extern "C"
    {
      ABI_CYTEXLAB_LOOM_CORE constexpr UINT64 LoomGetStackSize();
      ABI_CYTEXLAB_LOOM_CORE void LoomStackPush(MStackFrame Frame);
      ABI_CYTEXLAB_LOOM_CORE void LoomStackPop();
      ABI_CYTEXLAB_LOOM_CORE void LoomStackCapture(MStackCapture& Capture);
      ABI_CYTEXLAB_LOOM_CORE void LoomInitStack();
    }
  } // namespace Loom
} // namespace CytexLab