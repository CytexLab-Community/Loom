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

    struct MStorageClassData
    {
      UINT64 ClassID;
    };

    struct MStorageClass
    {
      UINT64 ClassID;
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

      virtual MStorageResult RegisterClass(const MStorageClassData& Request) = 0;

      virtual MStorageResult AddItem(MStorageItem& Result, const MStorageItemData& Request) = 0;
      virtual MStorageResult RemoveItem(const MStorageResult& Item) = 0;
      virtual MStorageResult GetItem(IUnknown** Object, const MStorageItem& Item) = 0;
      virtual MStorageResult ReleaseItem(const MStorageItem& Item) = 0;
    };
  } // namespace Interface
} // namespace Loom