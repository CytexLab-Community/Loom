// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include "ASL.Win32.Allocator.hpp"
#include "mem.hpp"
#include "sysutil.hpp"
#include "winimports.hpp"

UINT64 RunTime_ASL_Allocator_Win32::QueryObjectSize() { return sizeof(RunTime_ASL_Allocator_Win32); }

LPVOID RunTime_ASL_Allocator_Win32::QueryInterface(Loom::Interface::InterfaceID Interface)
{
  if (CompareInterfaceID(Interface, Loom::Interface::IMovable::QueryInterfaceID()))
    return (Loom::Interface::IMovable*)this;
  else if (CompareInterfaceID(Interface, Loom::Interface::IAllocator::QueryInterfaceID()))
    return (Loom::Interface::IAllocator*)this;
  return nullptr;
}

void RunTime_ASL_Allocator_Win32::AddRef() { this->refs++; }
void RunTime_ASL_Allocator_Win32::Release() { this->refs--; }

void RunTime_ASL_Allocator_Win32::Move(IMovable* Source)
{
  RunTime_ASL_Allocator_Win32* obj = (RunTime_ASL_Allocator_Win32*)Source;

  this->heap = obj->heap;
  this->sys_heap = obj->sys_heap;
  this->statistic = obj->statistic;
  this->statistic_sys_heap = obj->statistic_sys_heap;

  obj->heap = nullptr;
  obj->sys_heap = nullptr;

  LoomMemSet(&obj->statistic, 0x00, sizeof(obj->statistic));
  LoomMemSet(&obj->statistic_sys_heap, 0x00, sizeof(obj->statistic_sys_heap));
}

Loom::Interface::MAllocatorResult RunTime_ASL_Allocator_Win32::Init(UINT64 StartHeapSize, UINT64 StartSysHeapSize)
{
  Loom::Interface::MAllocatorResult res = {Loom::Interface::EAllocatorError::None, 0, &this->LastResult};

  if (StartSysHeapSize % sizeof(RunTime_ASL_Allocator_Win32_Item) != 0)
  {
    res.Error = Loom::Interface::EAllocatorError::ImplamentantionError;
    this->LastResult.Error = RunTime_ASL_Allocator_Win32_Error::InvalidStartSysHeapSize;
    return res;
  }

  this->heap = VirtualAlloc(nullptr, StartHeapSize, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);

  if (this->heap == nullptr)
  {
    UINT32 error = GetLastError();
    res.Error = Loom::Interface::EAllocatorError::SystemError;
    res.SystemError = error;
    this->LastResult.Error = RunTime_ASL_Allocator_Win32_Error::None;
    return res;
  }

  this->sys_heap = (RunTime_ASL_Allocator_Win32_Item*)VirtualAlloc(nullptr, StartSysHeapSize, MEM_RESERVE | MEM_COMMIT,
                                                                   PAGE_READWRITE);

  if (this->sys_heap == nullptr)
  {
    UINT32 error = GetLastError();
    res.Error = Loom::Interface::EAllocatorError::SystemError;
    res.SystemError = error;
    this->LastResult.Error = RunTime_ASL_Allocator_Win32_Error::None;
    return res;
  }

  this->new_handle = 0;

  this->statistic.Size = StartHeapSize;
  this->statistic.Free = StartHeapSize;
  this->statistic.Used = 0;
  this->statistic.Allocated = 0;
  this->statistic.TotalRefs = 0;
  this->statistic_sys_heap.Size = StartSysHeapSize;
  this->statistic_sys_heap.Free = StartSysHeapSize;
  this->statistic_sys_heap.Used = 0;

  return res;
}

Loom::Interface::MAllocatorResult RunTime_ASL_Allocator_Win32::DeInit()
{
  Loom::Interface::MAllocatorResult res = {Loom::Interface::EAllocatorError::None, 0, &this->LastResult};

  INT32 out = VirtualFree(this->heap, 0, MEM_RELEASE);

  if (out != 1)
  {
    UINT32 error = GetLastError();
    res.Error = Loom::Interface::EAllocatorError::SystemError;
    res.SystemError = error;
    this->LastResult.Error = RunTime_ASL_Allocator_Win32_Error::None;
    return res;
  }

  out = VirtualFree(this->sys_heap, 0, MEM_RELEASE);

  if (out != 1)
  {
    UINT32 error = GetLastError();
    res.Error = Loom::Interface::EAllocatorError::SystemError;
    res.SystemError = error;
    this->LastResult.Error = RunTime_ASL_Allocator_Win32_Error::None;
    return res;
  }

  this->heap = nullptr;
  this->sys_heap = nullptr;

  LoomMemSet(&this->statistic, 0x00, sizeof(this->statistic));
  LoomMemSet(&this->statistic_sys_heap, 0x00, sizeof(this->statistic_sys_heap));

  return res;
}

BOOL RunTime_ASL_Allocator_Win32::find_hope(UINT64 Request)
{
  UINT64 cur_offset = 0;

  for (UINT64 i = 0; i < this->statistic.Allocated; i++)
  {
    RunTime_ASL_Allocator_Win32_Item* item = &this->sys_heap[i];

    if (item->Offset - cur_offset >= Request)
      return true;

    cur_offset = item->Offset + item->Size;
  }

  if (this->statistic.Size - cur_offset >= Request)
    return true;

  return false;
}

UINT64 RunTime_ASL_Allocator_Win32::get_offset(UINT64 Request)
{
  UINT64 cur_offset = 0;

  for (UINT64 i = 0; i < this->statistic.Allocated; i++)
  {
    RunTime_ASL_Allocator_Win32_Item* item = &this->sys_heap[i];

    if (item->Offset - cur_offset >= Request)
      return cur_offset;

    cur_offset = item->Offset + item->Size;
  }

  return cur_offset;
}

RunTime_ASL_Allocator_Win32_SysResult RunTime_ASL_Allocator_Win32::extend_heap(UINT64 Request)
{
  RunTime_ASL_Allocator_Win32_SysResult res = {RunTime_ASL_Allocator_Win32_Error::None, 0};

  if (Request < this->statistic.Size)
  {
    res.Error = RunTime_ASL_Allocator_Win32_Error::InvalidRequest;
    return res;
  }

  if (this->statistic.TotalRefs != 0)
  {
    res.Error = RunTime_ASL_Allocator_Win32_Error::AllocatorIsHandle;
    return res;
  }

  LPVOID new_heap = VirtualAlloc(0, Request, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);

  if (new_heap == nullptr)
  {
    UINT32 error = GetLastError();
    res.Error = RunTime_ASL_Allocator_Win32_Error::SystemError;
    res.SystemError = error;
    return res;
  }

  LoomMemCopy(new_heap, this->heap, this->statistic.Size);

  INT32 out = VirtualFree(this->heap, 0, MEM_RELEASE);

  if (out != 1)
  {
    UINT32 error = GetLastError();
    res.Error = RunTime_ASL_Allocator_Win32_Error::SystemError;
    res.SystemError = error;
    return res;
  }

  this->heap = new_heap;

  this->statistic.Size = Request;
  this->statistic.Free = Request - this->statistic.Used;

  return res;
}

RunTime_ASL_Allocator_Win32_SysResult RunTime_ASL_Allocator_Win32::extend_sys_heap(UINT64 Request)
{
  RunTime_ASL_Allocator_Win32_SysResult res = {RunTime_ASL_Allocator_Win32_Error::None, 0};

  if (Request < this->statistic_sys_heap.Size)
  {
    res.Error = RunTime_ASL_Allocator_Win32_Error::InvalidRequest;
    return res;
  }

  LPVOID new_sys_heap = VirtualAlloc(nullptr, Request, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);

  if (new_sys_heap == nullptr)
  {
    UINT32 error = GetLastError();
    res.Error = RunTime_ASL_Allocator_Win32_Error::SystemError;
    res.SystemError = error;
    return res;
  }

  LoomMemCopy(new_sys_heap, this->sys_heap, this->statistic_sys_heap.Size);

  INT32 out = VirtualFree(this->sys_heap, 0, MEM_RELEASE);

  if (out != 1)
  {
    UINT32 error = GetLastError();
    res.Error = RunTime_ASL_Allocator_Win32_Error::SystemError;
    res.SystemError = error;
    return res;
  }

  this->sys_heap = (RunTime_ASL_Allocator_Win32_Item*)new_sys_heap;

  this->statistic_sys_heap.Size = Request;
  this->update_statistic_sys_heap();

  return res;
}

RunTime_ASL_Allocator_Win32_SysResult RunTime_ASL_Allocator_Win32::insert_item(UINT64 Handle, UINT64 Offset,
                                                                               UINT64 Size)
{
  RunTime_ASL_Allocator_Win32_SysResult res = {RunTime_ASL_Allocator_Win32_Error::None, 0};

  UINT64 required_size = this->statistic_sys_heap.Size + sizeof(RunTime_ASL_Allocator_Win32_Item);

  if (required_size > this->statistic_sys_heap.Size)
  {
    RunTime_ASL_Allocator_Win32_SysResult ex_res = this->extend_sys_heap(required_size * 2);

    if (ex_res.Error != RunTime_ASL_Allocator_Win32_Error::None)
      return ex_res;
  }

  UINT64 index = 0;
  BOOL found_index = false;

  for (UINT64 i = 0; i < this->statistic.Allocated; i++)
  {
    RunTime_ASL_Allocator_Win32_Item* item = &this->sys_heap[i];

    if (item->Offset > Offset)
    {
      index = i;
      found_index = true;
      break;
    }
  }

  if (found_index == false)
    index = this->statistic.Allocated;

  LoomMemCopy(&this->sys_heap[index + 1], &this->sys_heap[index],
              (this->statistic.Allocated - index) * sizeof(RunTime_ASL_Allocator_Win32_Item));

  RunTime_ASL_Allocator_Win32_Item* item = &this->sys_heap[index];

  item->Offset = Offset;
  item->Size = Size;
  item->Handle = Handle;
  item->Refs = 0;

  return res;
}

void RunTime_ASL_Allocator_Win32::fast_defragment()
{
  UINT64 cur_offset = 0;

  for (UINT64 i = 0; i < this->statistic.Allocated; i++)
  {
    RunTime_ASL_Allocator_Win32_Item* item = &this->sys_heap[i];

    if (item->Refs != 0)
    {
      cur_offset = item->Offset + item->Size;
      continue;
    }

    LoomMemCopy((LPBYTE)this->heap + cur_offset, (LPBYTE)this->heap + item->Offset, item->Size);

    item->Offset = cur_offset;
    cur_offset += item->Size;
  }
}

Loom::Interface::MAllocatorResult RunTime_ASL_Allocator_Win32::Allocate(Loom::Interface::MAllocatorHandle& Result,
                                                                        UINT64 Request)
{
  Loom::Interface::MAllocatorResult res = {Loom::Interface::EAllocatorError::None, 0, &this->LastResult};

  BOOL defragmented = false;

  while (true)
  {
    BOOL found_hope = this->find_hope(Request);

    if (found_hope == true)
      break;

    if (defragmented == false)
    {
      defragmented = true;
      this->fast_defragment();
    }
    else
    {
      RunTime_ASL_Allocator_Win32_SysResult sys_res = this->extend_heap(this->statistic.Size * 2);

      if (sys_res.Error != RunTime_ASL_Allocator_Win32_Error::None)
      {
        res.Error = Loom::Interface::EAllocatorError::ImplamentantionError;
        this->LastResult = sys_res;
        return res;
      }
    }
  }

  UINT64 offset = this->get_offset(Request);

  UINT64 handle = this->new_handle++;
  RunTime_ASL_Allocator_Win32_SysResult sys_res = this->insert_item(handle, offset, Request);

  if (sys_res.Error != RunTime_ASL_Allocator_Win32_Error::None)
  {
    this->new_handle--;

    this->LastResult = sys_res;
    res.Error = Loom::Interface::EAllocatorError::ImplamentantionError;
    return res;
  }

  Result.Handle = handle;

  this->statistic.Used += Request;
  this->statistic.Free -= Request;
  this->statistic.Allocated++;

  this->update_statistic_sys_heap();

  return res;
}

RunTime_ASL_Allocator_Win32_Item* RunTime_ASL_Allocator_Win32::get_item(UINT64 Handle)
{
  for (UINT64 i = 0; i < this->statistic.Allocated; i++)
  {
    if (this->sys_heap[i].Handle == Handle)
      return &this->sys_heap[i];
  }

  return nullptr;
}

void RunTime_ASL_Allocator_Win32::update_statistic_sys_heap()
{
  this->statistic_sys_heap.Used = this->statistic.Allocated * sizeof(RunTime_ASL_Allocator_Win32_Item);
  this->statistic_sys_heap.Free = this->statistic_sys_heap.Size - this->statistic_sys_heap.Used;
}

RunTime_ASL_Allocator_Win32_SysResult RunTime_ASL_Allocator_Win32::remove_item(UINT64 Handle)
{
  RunTime_ASL_Allocator_Win32_SysResult res = {RunTime_ASL_Allocator_Win32_Error::None, 0};

  UINT64 index = 0;
  BOOL found = false;

  for (UINT64 i = 0; i < this->statistic.Allocated; i++)
  {
    RunTime_ASL_Allocator_Win32_Item* item = &this->sys_heap[i];

    if (item->Handle == Handle)
    {
      index = i;
      found = true;
      break;
    }
  }

  if (found == false)
  {
    res.Error = RunTime_ASL_Allocator_Win32_Error::InvalidItem;
    return res;
  }

  LoomMemCopy(&this->sys_heap[index], &this->sys_heap[index + 1],
              (this->statistic.Allocated - index - 1) * sizeof(RunTime_ASL_Allocator_Win32_Item));

  return res;
}

Loom::Interface::MAllocatorResult RunTime_ASL_Allocator_Win32::Free(const Loom::Interface::MAllocatorHandle& Handle)
{
  Loom::Interface::MAllocatorResult res = {Loom::Interface::EAllocatorError::None, 0, &this->LastResult};

  RunTime_ASL_Allocator_Win32_Item* item = this->get_item(Handle.Handle);

  if (item == nullptr)
  {
    res.Error = Loom::Interface::EAllocatorError::ImplamentantionError;
    this->LastResult.Error = RunTime_ASL_Allocator_Win32_Error::InvalidItem;
    return res;
  }

  if (item->Refs != 0)
  {
    res.Error = Loom::Interface::EAllocatorError::ItemIsHandle;
    return res;
  }

  UINT64 item_size = item->Size;

  RunTime_ASL_Allocator_Win32_SysResult sys_res = this->remove_item(Handle.Handle);

  if (sys_res.Error != RunTime_ASL_Allocator_Win32_Error::None)
  {
    res.Error = Loom::Interface::EAllocatorError::ImplamentantionError;
    this->LastResult = sys_res;
    return res;
  }

  this->statistic.Used -= item_size;
  this->statistic.Free += item_size;
  this->statistic.Allocated--;
  this->update_statistic_sys_heap();

  return res;
}

Loom::Interface::MAllocatorResult
RunTime_ASL_Allocator_Win32::GetStatistic(Loom::Interface::MAllocatorStatistic& Result)
{
  Loom::Interface::MAllocatorResult res = {Loom::Interface::EAllocatorError::None, 0, &this->LastResult};
  Result = this->statistic;
  return res;
}

Loom::Interface::MAllocatorResult
RunTime_ASL_Allocator_Win32::GetStatisticSysHeap(Loom::Interface::MAllocatorStatisticSysHeap& Result)
{
  Loom::Interface::MAllocatorResult res = {Loom::Interface::EAllocatorError::None, 0, &this->LastResult};
  Result = this->statistic_sys_heap;
  return res;
}

Loom::Interface::MAllocatorResult RunTime_ASL_Allocator_Win32::IsValid(BOOL& Result)
{
  Loom::Interface::MAllocatorResult res = {Loom::Interface::EAllocatorError::None, 0, &this->LastResult};

  if (this->heap == nullptr)
  {
    Result = false;
    return res;
  }

  if (this->sys_heap == nullptr)
  {
    Result = false;
    return res;
  }

  Result = true;
  return res;
}

Loom::Interface::MAllocatorResult RunTime_ASL_Allocator_Win32::Resolve(LPVOID& Result,
                                                                       const Loom::Interface::MAllocatorHandle& Handle)
{
  Loom::Interface::MAllocatorResult res = {Loom::Interface::EAllocatorError::None, 0, &this->LastResult};

  RunTime_ASL_Allocator_Win32_Item* item = this->get_item(Handle.Handle);

  if (item == nullptr)
  {
    res.Error = Loom::Interface::EAllocatorError::ImplamentantionError;
    this->LastResult.Error = RunTime_ASL_Allocator_Win32_Error::InvalidItem;
    return res;
  }

  LPVOID ptr = (LPBYTE)this->heap + item->Offset;
  item->Refs++;

  this->statistic.TotalRefs++;

  Result = ptr;

  return res;
}

Loom::Interface::MAllocatorResult
RunTime_ASL_Allocator_Win32::UnResolve(const Loom::Interface::MAllocatorHandle& Handle)
{
  Loom::Interface::MAllocatorResult res = {Loom::Interface::EAllocatorError::None, 0, &this->LastResult};

  if (this->statistic.TotalRefs == 0)
  {
    res.Error = Loom::Interface::EAllocatorError::ImplamentantionError;
    this->LastResult.Error = RunTime_ASL_Allocator_Win32_Error::InvalidRequest;
    return res;
  }

  RunTime_ASL_Allocator_Win32_Item* item = this->get_item(Handle.Handle);

  if (item == nullptr)
  {
    res.Error = Loom::Interface::EAllocatorError::ImplamentantionError;
    this->LastResult.Error = RunTime_ASL_Allocator_Win32_Error::InvalidItem;
    return res;
  }

  if (item->Refs == 0)
  {
    res.Error = Loom::Interface::EAllocatorError::ImplamentantionError;
    this->LastResult.Error = RunTime_ASL_Allocator_Win32_Error::InvalidRequest;
    return res;
  }

  item->Refs--;
  this->statistic.TotalRefs--;

  return res;
}

Loom::Interface::MAllocatorResult
RunTime_ASL_Allocator_Win32::GetItemStatistic(Loom::Interface::MAllocatorItemStatistic& Result,
                                              const Loom::Interface::MAllocatorHandle& Handle)
{
  Loom::Interface::MAllocatorResult res = {Loom::Interface::EAllocatorError::None, 0, &this->LastResult};

  RunTime_ASL_Allocator_Win32_Item* item = this->get_item(Handle.Handle);

  if (item == nullptr)
  {
    res.Error = Loom::Interface::EAllocatorError::ImplamentantionError;
    this->LastResult.Error = RunTime_ASL_Allocator_Win32_Error::InvalidItem;
    return res;
  }

  Loom::Interface::MAllocatorItemStatistic stat = {item->Size, item->Refs};
  Result = stat;

  return res;
}

RunTime_ASL_Allocator_Win32::RunTime_ASL_Allocator_Win32() {}
RunTime_ASL_Allocator_Win32::~RunTime_ASL_Allocator_Win32() {}