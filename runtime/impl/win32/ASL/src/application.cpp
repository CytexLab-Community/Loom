// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include "application.hpp"
#include "Loom/Interface/IAllocator.hpp"
#include "sysutil.hpp"

UINT64 RunTime_ASL_Application_Win32::QueryObjectSize() { return sizeof(RunTime_ASL_Application_Win32); }

LPVOID RunTime_ASL_Application_Win32::QueryInterface(Loom::Interface::InterfaceID Interface) { return nullptr; }

void RunTime_ASL_Application_Win32::AddRef() { this->refs++; }

void RunTime_ASL_Application_Win32::Release() { this->refs--; }

Loom::Interface::IUnknown* RunTime_ASL_Application_Win32::QueryObject(Loom::Interface::InterfaceID Interface)
{
  if (CompareInterfaceID(Interface, Loom::Interface::IAllocator::QueryInterfaceID()))
  {
    return this->allocator;
  }

  return nullptr;
}
