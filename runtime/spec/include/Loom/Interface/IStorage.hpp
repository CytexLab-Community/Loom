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
    enum class EStorageError : UINT8
    {
      None = 0,
      SystemError = 1,
      InvalidItem = 2,
      InvalidClass = 3,
      AllocatorError = 4,
    };

#pragma pack(push, 8)
    struct MStorageResult
    {
      EStorageError Error;
      UINT32 SystemError;
      MAllocatorResult AllocatorResult;
    };

    struct MStorageClass
    {
      UINT64 ClassHandle;
    };

    struct MStorageItemData
    {
      MStorageClass Class;
      IUnknown* Object;
    };

    struct MStorageItem
    {
      UINT64 ItemID;
    };

    struct MStorageStastic
    {
      UINT64 TotalItems;
      UINT64 ResolvedItems;
      UINT64 TotalRefs;
      MAllocatorItemStatistic ObjectsHeap;
      MAllocatorItemStatistic SysHeap;
    };
#pragma pack(pop)

    class IStorage
    {
    public:
      virtual MStorageResult GetStastic(MStorageStastic& Result) = 0;

      virtual MStorageResult RegisterClass() = 0;

      virtual MStorageResult AddItem(MStorageItem& Result, const MStorageItemData& Request) = 0;
      virtual MStorageResult RemoveItem(const MStorageResult& Item) = 0;
      virtual MStorageResult GetItem(IUnknown** Object, const MStorageItem& Item) = 0;
      virtual MStorageResult ReleaseItem(const MStorageItem& Item) = 0;
    };
  } // namespace Interface
} // namespace Loom