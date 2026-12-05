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
  this->heap_size = obj->heap_size;
  this->sys_heap_size = obj->sys_heap_size;
  this->statistic = obj->statistic;

  this->heap = nullptr;
  this->sys_heap = nullptr;
  this->heap_size = 0;
  this->sys_heap_size = 0;

  LoomMemSet(&this->statistic, 0x00, sizeof(this->statistic));
}