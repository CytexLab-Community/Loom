// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#pragma once

#include "types.hpp"

#define MEM_COMMIT 0x00001000
#define MEM_RESERVE 0x00002000
#define MEM_RESET 0x00080000
#define MEM_RESET_UNDO 0x1000000
#define MEM_LARGE_PAGES 0x20000000
#define MEM_PHYSICAL 0x00400000
#define MEM_TOP_DOWN 0x00100000
#define MEM_WRITE_WATCH 0x00200000
#define MEM_DECOMMIT 0x00004000
#define MEM_RELEASE 0x00008000
#define MEM_COALESCE_PLACEHOLDERS 0x00000001
#define MEM_PRESERVE_PLACEHOLDER 0x00000002
#define PAGE_EXECUTE 0x10
#define PAGE_EXECUTE_READ 0x20
#define PAGE_EXECUTE_READWRITE 0x40
#define PAGE_EXECUTE_WRITECOPY 0x80
#define PAGE_NOACCESS 0x01
#define PAGE_READONLY 0x02
#define PAGE_READWRITE 0x04
#define PAGE_WRITECOPY 0x08
#define PAGE_TARGETS_INVALID 0x40000000
#define PAGE_TARGETS_NO_UPDATE 0x40000000
#define PAGE_GUARD 0x100
#define PAGE_NOCACHE 0x200
#define PAGE_WRITECOMBINE 0x400

extern "C"
{
  __declspec(dllimport) DWORD GetLastError();
  __declspec(dllimport) __attribute__((noreturn)) void ExitProcess(DWORD uExitCode);
  __declspec(dllimport) LPVOID VirtualAlloc(LPVOID lpAddress, UINT64 dwSize, DWORD flAllocationType, DWORD flProtect);
  __declspec(dllimport) INT32 VirtualFree(LPVOID lpAddress, UINT64 dwSize, DWORD dwFreeType);
  __declspec(dllimport) BOOL VirtualProtect(LPVOID lpAddress, UINT64 dwSize, DWORD flNewProtect,
                                            LPDWORD lpflOldProtect);
  __declspec(dllimport) LPVOID LoadLibraryW(LPCWCHAR lpLibFileName);
  __declspec(dllimport) LPVOID GetProcAddress(LPVOID hModule, LPCCHAR lpProcName);
  __declspec(dllimport) INT32 FreeLibrary(LPVOID hLibModule);
}