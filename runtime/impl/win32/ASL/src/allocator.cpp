// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include "ASL.Win32.Allocator.hpp"
#include "winimports.hpp"

UINT64 RunTime_ASL_Allocator_Win32::QueryObjectSize() { return sizeof(RunTime_ASL_Allocator_Win32); }
