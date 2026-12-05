// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#pragma once

#include "Loom/Interface/IApplication.hpp"

class RunTime_ASL_Application_Win32 : public Loom::Interface::IUnknown, Loom::Interface::IApplication
{
private:
  Loom::Interface::IUnknown* allocator;
  Loom::Interface::IUnknown* storage;
  Loom::Interface::IUnknown* queue;

  UINT64 refs;

public:
  // IUnkown
  UINT64 QueryObjectSize() override;
  LPVOID QueryInterface(Loom::Interface::InterfaceID Interface) override;
  void AddRef() override;
  void Release() override;

  // IApplication
  IUnknown * QueryObject(Loom::Interface::InterfaceID Interface) override;

  // RunTime_ASL_Application_Win32
  UINT64 QueryRefsCount();
  void PushObject(Loom::Interface::IUnknown* Object);
};