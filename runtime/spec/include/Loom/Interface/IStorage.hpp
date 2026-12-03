#pragma once

#include "IMovable.hpp"
#include "IUnknown.hpp"

namespace Loom
{
  namespace Interface
  {
    class IStorage : public virtual IUnknown, public virtual IMovable
    {
    public:
      class MStorageData
      {
      public:
        struct MStorageClassData
        {
          UINT64 ID;
        };

        struct MStorageClass
        {
          UINT64 ID;
          UINT64 Handle;
        };

        struct MStorageItemData
        {
          MStorageClass Class;
          IUnknown* Item;
        };

        struct MStorageItem
        {
          MStorageClassData Class;
          UINT64 Handle;
        };
      };

      class MStorageOperationsResult
      {
      public:
        enum class EStorageError : UINT8
        {
          None = 0,
          ClassIDIsHandle = 1,
          InvalidClass = 2,
          InvalidItem = 3,
          StorageFreezed = 4,
        };

        struct MStorageRegisterClassOperationResult
        {
          BOOL Success;
          EStorageError Error;
          MStorageData::MStorageClass Result;
        };

        struct MStorageGetClassOperationResult
        {
          BOOL Success;
          EStorageError Error;
          MStorageData::MStorageClass Result;
        };

        struct MStorageAddItemOperationResult
        {
          BOOL Success;
          EStorageError Error;
          MStorageData::MStorageItem Result;
        };

        struct MStorageGetItemOperationResult
        {
          BOOL Success;
          EStorageError Error;
          IUnknown* Result;
        };

        struct MStorageGetListItemsOperationResult
        {
          BOOL Success;
          EStorageError Error;
          MStorageData::MStorageItem List;
        };

        struct MStorageRemoveItemOperationResult
        {
          BOOL Success;
          EStorageError Error;
        };
      };

      virtual MStorageOperationsResult::MStorageRegisterClassOperationResult
      RegisterClass(MStorageData::MStorageClassData Class) = 0;
      virtual MStorageOperationsResult::MStorageGetClassOperationResult
      GetClass(MStorageData::MStorageClassData Class) = 0;

      virtual void Freeze() = 0;

      virtual MStorageOperationsResult::MStorageAddItemOperationResult AddItem(MStorageData::MStorageItemData Item) = 0;
      virtual MStorageOperationsResult::MStorageGetItemOperationResult GetItem(MStorageData::MStorageItem Item) = 0;
      virtual MStorageOperationsResult::MStorageGetListItemsOperationResult
      GetListItems(MStorageData::MStorageClass Class) = 0;
      virtual MStorageOperationsResult::MStorageRemoveItemOperationResult
      RemoveItem(MStorageData::MStorageItem Item) = 0;
    };
  } // namespace Interface
} // namespace Loom