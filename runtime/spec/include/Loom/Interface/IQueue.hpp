// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#pragma once

#include "IAllocator.hpp"
#include "IUnknown.hpp"
#include "types.hpp"

namespace Loom
{
  namespace Interface
  {
    enum class EQueueError : UINT8
    {
      None = 0,
      SystemError = 1,
      AllocatorError = 2,
    };

#pragma pack(push, 8)
    struct MQueueResult
    {
      EQueueError Error;
      UINT32 SystemError;
      MAllocatorResult AllocatorResult;
    };

    struct MQueueBranch
    {
      UINT64 BranchHandle;
    };

    struct MQueueItem
    {
      UINT64 Id;
      LPVOID Arg;
    };

    struct MQueueBranchStatistic
    {
      UINT64 Refs;
      UINT64 TotalItems;
    };

    struct MQueueStatistic
    {
      UINT64 TotalBranches;
      UINT64 TotalRefs;
    };
#pragma pack(pop)

    class IQueueBranch
    {
    public:
      virtual MQueueResult Pop(MQueueItem& Result) = 0;
      virtual MQueueResult Push(const MQueueItem& Item) = 0;
    };

    class IQueue
    {
    public:
      virtual MQueueResult GetCountBranchs(MQueueStatistic& Result) = 0;

      virtual MQueueResult RegisterBranch(MQueueBranch& Result) = 0;
      virtual MQueueResult DestroyBranch(const MQueueBranch& Branch) = 0;

      virtual MQueueResult GetBranch(IUnknown** Result, const MQueueBranch& Branch) = 0;
      virtual MQueueResult ReleaseBranch(const MQueueBranch& Branch) = 0;
      virtual MQueueResult GetBranchStatistic(MQueueBranchStatistic& Result, const MQueueBranch& Branch) = 0;
    };
  } // namespace Interface
} // namespace Loom