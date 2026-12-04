// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#pragma once

#include "core_abi.hpp"
#include "proc.hpp"
#include "types.hpp"

extern "C"
{
  LOOM_CORE_ABI void LoomInitStr(LoomProcSupport* LPS);

  LOOM_CORE_ABI UINT64 LoomStrLenU8(LPCCHAR Str);
  LOOM_CORE_ABI UINT64 LoomStrLenU16(LPCWCHAR Str);
  LOOM_CORE_ABI UINT64 LoomStrLenU32(LPCUCHAR Str);

  LOOM_CORE_ABI void LoomStrCopyU8(LPCHAR To, LPCCHAR From);
  LOOM_CORE_ABI void LoomStrCopyU16(LPWCHAR To, LPCWCHAR From);
  LOOM_CORE_ABI void LoomStrCopyU32(LPUCHAR To, LPCUCHAR From);

  LOOM_CORE_ABI BOOL LoomStrCmpU8(LPCCHAR Str1, LPCCHAR Str2);
  LOOM_CORE_ABI BOOL LoomStrCmpU16(LPCWCHAR Str1, LPCWCHAR Str2);
  LOOM_CORE_ABI BOOL LoomStrCmpU32(LPCUCHAR Str1, LPCUCHAR Str2);

  LOOM_CORE_ABI void LoomStrSetU8(LPCHAR To, CHAR Sym);
  LOOM_CORE_ABI void LoomStrSetU16(LPWCHAR To, WCHAR Sym);
  LOOM_CORE_ABI void LoomStrSetU32(LPUCHAR To, UCHAR Sym);

  LOOM_CORE_ABI LPCCHAR LoomStrStrU8(LPCCHAR Where, LPCCHAR What);
  LOOM_CORE_ABI LPCWCHAR LoomStrStrU16(LPCWCHAR Where, LPCWCHAR What);
  LOOM_CORE_ABI LPCUCHAR LoomStrStrU32(LPCUCHAR Where, LPCUCHAR What);
}