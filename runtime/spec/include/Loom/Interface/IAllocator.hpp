// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#pragma once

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
#pragma pack(pop)

    class IAllocator
    {
    public:
      virtual MAllocatorResult GetStatistic(MAllocatorStatistic& Result) = 0;
      virtual MAllocatorResult IsValid(BOOL& Result) = 0;

      virtual MAllocatorResult Allocate(MAllocatorHandle& Result, UINT64 Request) = 0;
      virtual MAllocatorResult Free(const MAllocatorHandle& Handle) = 0;
      virtual MAllocatorResult ReSize(const MAllocatorHandle& Handle) = 0;

      virtual MAllocatorResult Resolve(LPVOID& Result, const MAllocatorHandle& Handle) = 0;
      virtual MAllocatorResult UnResolve(const MAllocatorHandle& Handle) = 0;
      virtual MAllocatorResult GetRefs(const MAllocatorHandle& Handle) = 0;
      virtual MAllocatorResult GetItemStatistic(MAllocatorItemStatistic& Result, const MAllocatorHandle& Handle) = 0;
    };
  } // namespace Interface
} // namespace Loom