// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include "ASL.Win32.ABI.hpp"
#include "winimports.hpp"

extern "C"
{
  LOOM_RUNTIME_ASL_WINDOWS_ABI __attribute__((noreturn)) INT32 _purecall() { ExitProcess(-2); }
}