// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#pragma once

#include "ASL.Win32.ABI.hpp"
#include "Loom/Interface/IAllocator.hpp"
#include "Loom/Interface/IMovable.hpp"
#include "Loom/Interface/IUnknown.hpp"

struct RunTime_ASL_Allocator_Win32_Item
{
  UINT64 Size;
  UINT64 Offset;
  UINT64 Refs;
  UINT64 Handle;
};

enum class RunTime_ASL_Allocator_Win32_Error : UINT8
{
  None = 0,
  InvalidStartSysHeapSize = 1,
  SystemError = 2,
  InvalidRequest = 3,
  AllocatorIsHandle = 4,
  InvalidItem = 5,
};

struct RunTime_ASL_Allocator_Win32_SysResult
{
  RunTime_ASL_Allocator_Win32_Error Error;
  UINT32 SystemError;
};

class RunTime_ASL_Allocator_Win32 : public Loom::Interface::IUnknown,
                                    Loom::Interface::IMovable,
                                    Loom::Interface::IAllocator
{
private:
  RunTime_ASL_Allocator_Win32_Item* sys_heap;
  LPVOID heap;

  UINT64 refs;

  UINT64 new_handle;

  Loom::Interface::MAllocatorStatistic statistic;
  Loom::Interface::MAllocatorStatisticSysHeap statistic_sys_heap;

  BOOL find_hope(UINT64 Request);
  UINT64 get_offset(UINT64 Request);
  RunTime_ASL_Allocator_Win32_SysResult extend_heap(UINT64 Request);
  RunTime_ASL_Allocator_Win32_SysResult insert_item(UINT64 Handle, UINT64 Offset, UINT64 Size);
  RunTime_ASL_Allocator_Win32_SysResult extend_sys_heap(UINT64 Request);
  RunTime_ASL_Allocator_Win32_Item* get_item(UINT64 Handle);
  void fast_defragment();
  RunTime_ASL_Allocator_Win32_SysResult remove_item(UINT64 Handle);
  void update_statistic_sys_heap();

public:
  // IUnknown
  UINT64 QueryObjectSize() override;
  LPVOID QueryInterface(Loom::Interface::InterfaceID Interface) override;
  void AddRef() override;
  void Release() override;

  // IMovable
  void Move(IMovable* Source) override;

  // IAllocator
  Loom::Interface::MAllocatorResult GetStatistic(Loom::Interface::MAllocatorStatistic& Result) override;
  Loom::Interface::MAllocatorResult GetStatisticSysHeap(Loom::Interface::MAllocatorStatisticSysHeap& Result) override;
  Loom::Interface::MAllocatorResult IsValid(BOOL& Result) override;
  Loom::Interface::MAllocatorResult Allocate(Loom::Interface::MAllocatorHandle& Result, UINT64 Request) override;
  Loom::Interface::MAllocatorResult Free(const Loom::Interface::MAllocatorHandle& Handle) override;
  Loom::Interface::MAllocatorResult Resolve(LPVOID& Result, const Loom::Interface::MAllocatorHandle& Handle) override;
  Loom::Interface::MAllocatorResult UnResolve(const Loom::Interface::MAllocatorHandle& Handle) override;
  Loom::Interface::MAllocatorResult GetItemStatistic(Loom::Interface::MAllocatorItemStatistic& Result,
                                                     const Loom::Interface::MAllocatorHandle& Handle) override;

  // RunTime_ASL_Allocator_Win32
  LOOM_RUNTIME_ASL_WINDOWS_ABI RunTime_ASL_Allocator_Win32();
  LOOM_RUNTIME_ASL_WINDOWS_ABI ~RunTime_ASL_Allocator_Win32();

  RunTime_ASL_Allocator_Win32(RunTime_ASL_Allocator_Win32&) = delete;
  RunTime_ASL_Allocator_Win32(RunTime_ASL_Allocator_Win32&&) = delete;
  RunTime_ASL_Allocator_Win32& operator=(const RunTime_ASL_Allocator_Win32&) = delete;
  RunTime_ASL_Allocator_Win32& operator=(const RunTime_ASL_Allocator_Win32&&) = delete;

  RunTime_ASL_Allocator_Win32_SysResult LastResult;

  LOOM_RUNTIME_ASL_WINDOWS_ABI Loom::Interface::MAllocatorResult Init(UINT64 StartHeapSize, UINT64 StartSysHeapSize);
  LOOM_RUNTIME_ASL_WINDOWS_ABI Loom::Interface::MAllocatorResult DeInit();
};