// Copyright (c) 2026, CytexLab Community

#pragma once

namespace CytexLab
{
  namespace Loom
  {
    using INT8 = __INT8_TYPE__;
    using INT16 = __INT16_TYPE__;
    using INT32 = __INT32_TYPE__;
    using INT64 = __INT64_TYPE__;
    using UINT8 = __UINT8_TYPE__;
    using UINT16 = __UINT16_TYPE__;
    using UINT32 = __UINT32_TYPE__;
    using UINT64 = __UINT64_TYPE__;

    using LPINT8 = INT8*;
    using LPINT16 = INT16*;
    using LPINT32 = INT32*;
    using LPINT64 = INT64*;
    using LPUINT8 = UINT8*;
    using LPUINT16 = UINT16*;
    using LPUINT32 = UINT32*;
    using LPUINT64 = UINT64*;

    using LPCINT8 = const INT8*;
    using LPCINT16 = const INT16*;
    using LPCINT32 = const INT32*;
    using LPCINT64 = const INT64*;
    using LPCUINT8 = const UINT8*;
    using LPCUINT16 = const UINT16*;
    using LPCUINT32 = const UINT32*;
    using LPCUINT64 = const UINT64*;

    using BYTE = UINT8;
    using WORD = UINT16;
    using DWORD = UINT32;
    using QWORD = UINT64;

    using LPBYTE = BYTE*;
    using LPWORD = WORD*;
    using LPDWORD = DWORD*;
    using LPQWORD = QWORD*;

    using LPCBYTE = const BYTE*;
    using LPCWORD = const WORD*;
    using LPCDWORD = const DWORD*;
    using LPCQWORD = const QWORD*;

    using CHAR = UINT8;
    using WCHAR = UINT16;
    using UCHAR = UINT32;

    using LPCHAR = CHAR*;
    using LPWCHAR = WCHAR*;
    using LPUCHAR = UCHAR*;

    using LPCCHAR = const CHAR*;
    using LPCWCHAR = const WCHAR*;
    using LPCUCHAR = const UCHAR*;

    using LPVOID = void*;
    using LPCVOID = const void*;
  } // namespace Loom
} // namespace CytexLab

#define MACRO_STR(s) (reinterpret_cast<LPCCHAR>(s))
#define MACRO_WSTR(s) (reinterpret_cast<LPCWCHAR>(L s))
#define MACRO_USTR(s) (reinterpret_cast<LPCUCHAR>(U s))