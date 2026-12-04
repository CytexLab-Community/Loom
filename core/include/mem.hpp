// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#pragma once

#include "core_abi.hpp"
#include "proc.hpp"
#include "types.hpp"

extern "C"
{
  LOOM_CORE_ABI void LoomInitMem(LoomProcSupport* LPS);

  LOOM_CORE_ABI LPVOID memcpy(LPVOID Dest, LPCVOID Source, UINT64 Size);
  LOOM_CORE_ABI LPVOID memmove(LPVOID Dest, LPCVOID Source, UINT64 Size);
  LOOM_CORE_ABI LPVOID memset(LPVOID Dest, INT32 Byte, UINT64 Size);

  LOOM_CORE_ABI void LoomMemCopy(LPVOID To, LPCVOID From, UINT64 Size);
  LOOM_CORE_ABI void LoomMemSet(LPVOID To, BYTE Byte, UINT64 Size);
  LOOM_CORE_ABI void LoomMemSetWord(LPVOID To, WORD Word, UINT64 Size);
  LOOM_CORE_ABI void LoomMemSetDoubleWord(LPVOID To, DWORD DoubleWord, UINT64 Size);
  LOOM_CORE_ABI void LoomMemSetQuadWord(LPVOID To, QWORD QuadWord, UINT64 Size);
}