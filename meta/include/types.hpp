// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#pragma once

/*
 * Базовые типы
 */

// Базовые числовые типы
typedef __INT8_TYPE__ INT8;
typedef __INT16_TYPE__ INT16;
typedef __INT32_TYPE__ INT32;
typedef __INT64_TYPE__ INT64;
typedef __UINT8_TYPE__ UINT8;
typedef __UINT16_TYPE__ UINT16;
typedef __UINT32_TYPE__ UINT32;
typedef __UINT64_TYPE__ UINT64;

// Альтернативные имена для удобства
typedef UINT8 BYTE;
typedef UINT16 WORD;
typedef UINT32 DWORD;
typedef UINT64 QWORD;
typedef UINT8 CHAR;
typedef UINT16 WCHAR;
typedef UINT32 UCHAR;
typedef UINT8 BOOL;

/*
 * Указатели
 */

// Простые указатели
typedef INT8* LPINT8;
typedef INT16* LPINT16;
typedef INT32* LPINT32;
typedef INT64* LPINT64;
typedef UINT8* LPUINT8;
typedef UINT16* LPUINT16;
typedef UINT32* LPUINT32;
typedef UINT64* LPUINT64;
typedef BYTE* LPBYTE;
typedef WORD* LPWORD;
typedef DWORD* LPDWORD;
typedef QWORD* LPQWORD;
typedef CHAR* LPCHAR;
typedef WCHAR* LPWCHAR;
typedef UCHAR* LPUCHAR;
typedef BOOL* LPBOOL;
typedef void* LPVOID;

// Константные указатели
typedef const INT8* LPCINT8;
typedef const INT16* LPCINT16;
typedef const INT32* LPCINT32;
typedef const INT64* LPCINT64;
typedef const UINT8* LPCUINT8;
typedef const UINT16* LPCUINT16;
typedef const UINT32* LPCUINT32;
typedef const UINT64* LPCUINT64;
typedef const BYTE* LPCBYTE;
typedef const WORD* LPCWORD;
typedef const DWORD* LPCDWORD;
typedef const QWORD* LPCQWORD;
typedef const CHAR* LPCCHAR;
typedef const WCHAR* LPCWCHAR;
typedef const UCHAR* LPCUCHAR;
typedef const BOOL* LPCBOOL;
typedef const void* LPCVOID;

/**
 * Константы
 */

// Пока что, никаких констант нету :)

/**
 * Макросы
 */

#define P (LPCCHAR)
#define PL (LPCWCHAR) L
#define PU (LPCUCHAR) U