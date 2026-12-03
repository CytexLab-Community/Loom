#pragma once

#include "types.hpp"

namespace Loom
{
  namespace Interface
  {
    class IUnknown
    {
    public:
#ifdef LOOM_DEBUG
      using InterfaceID = LPCCHAR;
      using InterfaceImplamentantionID = LPCCHAR;
#else
      using InterfaceID = UINT64;
      using InterfaceImplamentantionID = UINT64;
#endif

      virtual UINT64 GetInterfaceCount() = 0;
      virtual InterfaceID GetInterface(UINT64 Index) = 0;
      virtual InterfaceImplamentantionID GetInterfaceImplamentantion(InterfaceID) = 0;
      virtual BOOL IsAvailableCast(InterfaceID Interface) = 0;
    };
  } // namespace Interface
} // namespace Loom