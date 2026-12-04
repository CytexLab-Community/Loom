#pragma once

#include "types.hpp"

namespace Loom
{
  namespace Interface
  {
#pragma pack(push, 8)
    struct InterfaceID
    {
      UINT64 DeveloperHash;
      UINT64 ProjectHash;
      UINT64 ComponentHash;
      UINT32 InterfaceVersion;
    };
#pragma pack(pop)

    class IUnknown
    {
    public:
      virtual UINT64 QueryObjectSize() = 0;
      virtual UINT64 QueryInterfaceCount() = 0;
      virtual LPVOID QueryInterface(InterfaceID Interface) = 0;
      virtual BOOL IsAvailableCast(InterfaceID Interface) = 0;
      virtual void AddRef() = 0;
      virtual void Release() = 0;
    };
  } // namespace Interface
} // namespace Loom