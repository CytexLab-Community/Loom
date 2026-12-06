// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#pragma once

#include "IUnknown.hpp"
#include "types.hpp"

namespace Loom
{
  namespace Interface
  {
    enum class EAllocatorError : UINT8
    {
      None = 0,
      NullPointer = 1,
      InvalidHandle = 2,
      AllocatorIsHandle = 3,
      SystemError = 4,
      ImplamentantionError = 5,
      ItemIsHandle = 6,
    };

#pragma pack(push, 8)
    struct MAllocatorHandle
    {
      UINT64 Handle;
    };

    struct MAllocatorResult
    {
      EAllocatorError Error;
      UINT32 SystemError;
      LPVOID ImplamentantionResult;
    };

    struct MAllocatorItemStatistic
    {
      UINT64 Size;
      UINT64 Refs;
    };

    struct MAllocatorStatistic
    {
      UINT64 Size;
      UINT64 Free;
      UINT64 Used;
      UINT64 Allocated;
      UINT64 TotalRefs;
    };

    struct MAllocatorStatisticSysHeap
    {
      UINT64 Size;
      UINT64 Used;
      UINT64 Free;
    };
#pragma pack(pop)

    class IAllocator
    {
    public:
      static InterfaceID QueryInterfaceID()
      {
        return {(UINT64)0xc3a7a480717bc92c, // CytexLab
                (UINT64)0x33d0fa882c35523c, // Loom
                (UINT64)0x00a3836715795fe3, // Specification.RunTime.Allocator
                1};
      }

      virtual MAllocatorResult GetStatistic(MAllocatorStatistic& Result) = 0;
      virtual MAllocatorResult GetStatisticSysHeap(MAllocatorStatisticSysHeap& Result) = 0;
      virtual MAllocatorResult IsValid(BOOL& Result) = 0;

      virtual MAllocatorResult Allocate(MAllocatorHandle& Result, UINT64 Request) = 0;
      virtual MAllocatorResult Free(const MAllocatorHandle& Handle) = 0;
      virtual MAllocatorResult ReSize(MAllocatorHandle& NewHandle, const MAllocatorHandle& Handle) = 0;

      virtual MAllocatorResult Resolve(LPVOID& Result, const MAllocatorHandle& Handle) = 0;
      virtual MAllocatorResult UnResolve(const MAllocatorHandle& Handle) = 0;
      virtual MAllocatorResult GetItemStatistic(MAllocatorItemStatistic& Result, const MAllocatorHandle& Handle) = 0;
    };
  } // namespace Interface
} // namespace Loom