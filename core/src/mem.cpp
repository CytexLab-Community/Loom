// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include "mem.hpp"
#include "immintrin.h"
#include "mmintrin.h"
#include "stack.hpp"

typedef void (*loom_mem_simd_memcopy_t)(LPVOID To, LPCVOID From, UINT64 Size);
typedef void (*loom_mem_simd_memset_t)(LPVOID To, BYTE Byte, UINT64 Size);
typedef void (*loom_mem_simd_memset_word_t)(LPVOID To, WORD Word, UINT64 Size);
typedef void (*loom_mem_simd_memset_doubleword_t)(LPVOID To, DWORD DoubleWord, UINT64 Size);
typedef void (*loom_mem_simd_memset_quadword_t)(LPVOID To, QWORD QuadWord, UINT64 Size);

loom_mem_simd_memcopy_t loom_mem_simd_memcopy_ltr;
loom_mem_simd_memcopy_t loom_mem_simd_memcopy_rtl;
loom_mem_simd_memset_t loom_mem_simd_memset;
loom_mem_simd_memset_word_t loom_mem_simd_memset_word;
loom_mem_simd_memset_doubleword_t loom_mem_simd_memset_doubleword;
loom_mem_simd_memset_quadword_t loom_mem_simd_memset_quadword;

__attribute__((target("avx"))) void __loom_memcopy_ltr_avx(LPVOID To, LPCVOID From, UINT64 Size)
{
  LOOM_STACK()

  if (To == nullptr || From == nullptr)
    return;

  LPBYTE d = (LPBYTE)To;
  LPCBYTE s = (LPCBYTE)From;

  while (Size > 0)
  {
    if ((UINT64)d % 32 == 0)
      break;

    *d++ = *s++;
    Size--;
  }

  if ((UINT64)s % 32 != 0)
    goto memcopy_ltr_un_avx;

  while (Size >= 32)
  {
    __m256 r = _mm256_load_ps((const float*)s);
    _mm256_store_ps((float*)d, r);

    s += 32;
    d += 32;
    Size -= 32;
  }

  if (Size >= 16)
  {
    __m128 r = _mm_load_ps((const float*)s);
    _mm_store_ps((float*)d, r);

    d += 16;
    s += 16;
    Size -= 16;
  }

  while (Size > 0)
  {
    *d++ = *s++;
    Size--;
  }

  return;

memcopy_ltr_un_avx:
  while (Size >= 32)
  {
    __m256 r = _mm256_loadu_ps((const float*)s);
    _mm256_store_ps((float*)d, r);

    d += 32;
    s += 32;
    Size -= 32;
  }

  if (Size >= 16)
  {
    __m128 r = _mm_loadu_ps((const float*)s);
    _mm_store_ps((float*)d, r);

    d += 32;
    s += 32;
    Size -= 32;
  }

  while (Size > 0)
  {
    *d++ = *s++;
    Size--;
  }
}

__attribute__((target("sse2"))) void __loom_memcopy_ltr_sse2(LPVOID To, LPCVOID From, UINT64 Size)
{
  LOOM_STACK()

  if (To == nullptr || From == nullptr)
    return;

  LPBYTE d = (LPBYTE)To;
  LPCBYTE s = (LPCBYTE)From;

  while (Size > 0)
  {
    if ((UINT64)d % 16 == 0)
      break;

    *d++ = *s++;
    Size--;
  }

  if ((UINT64)s % 16 != 0)
    goto memcopy_ltr_un_sse2;

  while (Size >= 16)
  {
    __m128 r = _mm_load_ps((const float*)s);
    _mm_store_ps((float*)d, r);

    d += 16;
    s += 16;
    Size -= 16;
  }

  while (Size > 0)
  {
    *d++ = *s++;
    Size--;
  }

  return;

memcopy_ltr_un_sse2:
  while (Size >= 16)
  {
    __m128 r = _mm_loadu_ps((const float*)s);
    _mm_store_ps((float*)d, r);

    d += 16;
    s += 16;
    Size -= 16;
  }

  while (Size > 0)
  {
    *d++ = *s++;
    Size--;
  }
}

void __loom_memcopy_ltr_cpu(LPVOID To, LPCVOID From, UINT64 Size)
{
  LOOM_STACK()

  if (To == nullptr || From == nullptr)
    return;

  LPBYTE d = (LPBYTE)To;
  LPCBYTE s = (LPCBYTE)From;

  while (Size-- > 0)
  {
    *d++ = *s++;
  }
}

__attribute__((target("avx"))) void __loom_memcopy_rtl_avx(LPVOID To, LPCVOID From, UINT64 Size)
{
  LOOM_STACK()

  if (To == nullptr || From == nullptr)
    return;

  LPBYTE d = (LPBYTE)To;
  LPCBYTE s = (LPCBYTE)From;

  d += Size;
  s += Size;

  while (Size > 0)
  {
    if ((UINT64)d % 32 == 0)
      break;

    *d-- = *s--;
    Size--;
  }

  if ((UINT64)s % 32 != 0)
    goto memcopy_rtl_un_avx;

  while (Size >= 32)
  {
    __m256 r = _mm256_load_ps((const float*)s);
    _mm256_store_ps((float*)d, r);

    d -= 32;
    s -= 32;
    Size -= 32;
  }

  if (Size >= 16)
  {
    __m128 r = _mm_load_ps((const float*)s);
    _mm_store_ps((float*)d, r);

    d -= 16;
    s -= 16;
    Size -= 16;
  }

  while (Size > 0)
  {
    *d-- = *s--;
    Size--;
  }

  return;

memcopy_rtl_un_avx:
  while (Size >= 32)
  {
    __m256 r = _mm256_loadu_ps((const float*)s);
    _mm256_store_ps((float*)d, r);

    d -= 32;
    s -= 32;
    Size -= 32;
  }

  if (Size >= 16)
  {
    __m128 r = _mm_loadu_ps((const float*)s);
    _mm_store_ps((float*)d, r);

    d -= 16;
    s -= 16;
    Size -= 16;
  }

  while (Size > 0)
  {
    *d-- = *s--;
    Size--;
  }
}

__attribute__((target("sse2"))) void __loom_memcopy_rtl_sse2(LPVOID To, LPCVOID From, UINT64 Size)
{
  LOOM_STACK()

  if (To == nullptr || From == nullptr)
    return;

  LPBYTE d = (LPBYTE)To;
  LPCBYTE s = (LPCBYTE)From;

  d += Size;
  s += Size;

  while (Size > 0)
  {
    if ((UINT64)d % 16 == 0)
      break;

    *d-- = *s--;
    Size--;
  }

  if ((UINT64)s % 16 == 0)
    goto memcopy_rtl_un_sse2;

  while (Size >= 16)
  {
    __m128 r = _mm_load_ps((const float*)s);
    _mm_store_ps((float*)d, r);

    d -= 16;
    s -= 16;
    Size -= 16;
  }

  while (Size > 0)
  {
    *d-- = *s--;
    Size--;
  }

  return;

memcopy_rtl_un_sse2:
  while (Size >= 16)
  {
    __m128 r = _mm_loadu_ps((const float*)s);
    _mm_store_ps((float*)d, r);

    d -= 16;
    s -= 16;
    Size -= 16;
  }

  while (Size > 0)
  {
    *d-- = *s--;
    Size--;
  }
}

void __loom_memcopy_rtl_cpu(LPVOID To, LPCVOID From, UINT64 Size)
{
  LOOM_STACK()

  if (To == nullptr || From == nullptr)
    return;

  LPBYTE d = (LPBYTE)To;
  LPCBYTE s = (LPCBYTE)From;

  d += Size;
  s += Size;

  while (Size-- > 0)
  {
    *d-- = *s--;
  }
}

LOOM_CORE_ABI void LoomMemCopy(LPVOID To, LPCVOID From, UINT64 Size)
{
  LOOM_STACK()

  if (To < From)
    loom_mem_simd_memcopy_ltr(To, From, Size);
  else
    loom_mem_simd_memcopy_rtl(To, From, Size);
}

__attribute__((target("avx"))) void __loom_memset_avx(LPVOID To, BYTE Byte, UINT64 Size)
{
  LOOM_STACK()

  if (To == nullptr)
    return;

  __attribute__((aligned(32))) BYTE tmp[32];
  for (UINT8 i = 0; i < 32; i++)
    tmp[i] = Byte;
  __m256 r = _mm256_load_ps((const float*)tmp);

  LPBYTE d = (LPBYTE)To;

  while (Size > 0)
  {
    if ((UINT64)d % 32 == 0)
      break;

    *d++ = Byte;
  }

  while (Size >= 32)
  {
    _mm256_store_ps((float*)d, r);

    d += 32;
    Size -= 32;
  }

  if (Size >= 16)
  {
    __m128 r2 = _mm256_castps256_ps128(r);
    _mm_store_ps((float*)d, r2);

    d += 16;
    Size -= 16;
  }

  while (Size > 0)
  {
    *d++ = Byte;
    Size--;
  }
}

__attribute__((target("sse2"))) void __loom_memset_sse2(LPVOID To, BYTE Byte, UINT64 Size)
{
  LOOM_STACK()

  if (To == nullptr)
    return;

  __attribute__((aligned(16))) BYTE tmp[16];
  for (UINT8 i = 0; i < 16; i++)
    tmp[i] = Byte;
  __m128 r = _mm_load_ps((const float*)tmp);

  LPBYTE d = (LPBYTE)To;

  while (Size > 0)
  {
    if ((UINT64)d % 16 == 0)
      break;

    *d++ = Byte;
    Size--;
  }

  while (Size >= 16)
  {
    _mm_store_ps((float*)d, r);

    d += 16;
    Size -= 16;
  }

  while (Size > 0)
  {
    *d++ = Byte;
    Size--;
  }
}

void __loom_memset_cpu(LPVOID To, BYTE Byte, UINT64 Size)
{
  LOOM_STACK()

  if (To == nullptr)
    return;

  LPBYTE d = (LPBYTE)To;

  while (Size-- > 0)
  {
    *d++ = Byte;
  }
}

LOOM_CORE_ABI void LoomMemSet(LPVOID To, BYTE Byte, UINT64 Size)
{
  LOOM_STACK()
  loom_mem_simd_memset(To, Byte, Size);
}

__attribute__((target("avx"))) void __loom_memset_word_avx(LPVOID To, WORD Word, UINT64 Size)
{
  LOOM_STACK()

  if (To == nullptr)
    return;

  LPBYTE d = (LPBYTE)To;
  UINT8 f = 0;

  while (Size > 0)
  {
    if ((UINT64)To % 32 == 0)
      break;

    *d++ = Word >> (f * 8);
    f = (f + 1) % 2;
    Size--;
  }

  __attribute__((aligned(32))) BYTE tmp[32];
  for (UINT8 i = 0; i < 32; i++)
  {
    tmp[i] = Word >> (f * 8);
    f = (f + 1) % 2;
  }
  __m256 r = _mm256_load_ps((const float*)tmp);

  while (Size >= 32)
  {
    _mm256_store_ps((float*)d, r);

    d += 32;
    Size -= 32;
  }

  if (Size >= 16)
  {
    __m128 r2 = _mm256_castps256_ps128(r);
    _mm_store_ps((float*)d, r2);

    d += 16;
    Size -= 16;
  }

  while (Size > 0)
  {
    *d++ = Word >> (f * 8);
    f = (f + 1);
    Size--;
  }
}

__attribute__((target("sse2"))) void __loom_memset_word_sse2(LPVOID To, WORD Word, UINT64 Size)
{
  LOOM_STACK()

  if (To == nullptr)
    return;

  LPBYTE d = (LPBYTE)To;
  UINT8 f = 0;

  while (Size > 0)
  {
    if ((UINT64)d % 16 == 0)
      break;

    *d++ = Word >> (f * 8);
    f = (f + 1) % 2;
    Size--;
  }

  __attribute__((aligned(16))) BYTE tmp[16];
  for (UINT8 i = 0; i < 16; i++)
  {
    tmp[i] = Word >> (f * 8);
    f = (f + 1) % 2;
  }
  __m128 r = _mm_load_ps((const float*)tmp);

  while (Size >= 16)
  {
    _mm_store_ps((float*)d, r);

    d += 16;
    Size -= 16;
  }

  while (Size > 0)
  {
    *d++ = Word >> (f * 8);
    f = (f + 1) % 2;
    Size--;
  }
}

void __loom_memset_word_cpu(LPVOID To, WORD Word, UINT64 Size)
{
  LOOM_STACK()

  if (To == nullptr)
    return;

  LPBYTE d = (LPBYTE)To;
  UINT8 f = 0;

  while (Size-- > 0)
  {
    *d++ = Word >> (f * 8);
    f = (f + 1) % 2;
  }
}

LOOM_CORE_ABI void LoomMemSetWord(LPVOID To, WORD Word, UINT64 Size)
{
  LOOM_STACK()
  loom_mem_simd_memset_word(To, Word, Size);
}

__attribute__((target("avx"))) void __loom_memset_doubleword_avx(LPVOID To, DWORD DoubleWord, UINT64 Size)
{
  LOOM_STACK()

  if (To == nullptr)
    return;

  LPBYTE d = (LPBYTE)To;
  UINT8 f = 0;

  while (Size > 0)
  {
    *d++ = DoubleWord >> (f * 8);
    f = (f + 1) % 4;
    Size--;
  }

  __attribute__((aligned(32))) BYTE tmp[32];
  for (UINT8 i = 0; i < 32; i++)
  {
    tmp[i] = DoubleWord >> (f * 8);
    f = (f + 1) % 4;
  }
  __m256 r = _mm256_load_ps((const float*)tmp);

  while (Size >= 32)
  {
    _mm256_store_ps((float*)d, r);

    d += 32;
    Size -= 32;
  }

  if (Size >= 16)
  {
    __m128 r2 = _mm256_castps256_ps128(r);
    _mm_store_ps((float*)d, r2);

    d += 16;
    Size -= 16;
  }

  while (Size > 0)
  {
    *d++ = DoubleWord >> (f * 8);
    f = (f + 1) % 4;
    Size--;
  }
}

__attribute__((target("sse2"))) void __loom_memset_doubleword_sse2(LPVOID To, DWORD DoubleWord, UINT64 Size)
{
  LOOM_STACK()

  if (To == nullptr)
    return;

  LPBYTE d = (LPBYTE)To;
  UINT8 f = 0;

  while (Size > 0)
  {
    if ((UINT64)d % 16 == 0)
      break;

    *d++ = DoubleWord >> (f * 8);
    f = (f + 1) % 4;
    Size--;
  }

  __attribute__((aligned(16))) BYTE tmp[16];
  for (UINT8 i = 0; i < 16; i++)
  {
    tmp[i] = DoubleWord >> (f * 8);
    f = (f + 1) % 4;
  }
  __m128 r = _mm_load_ps((const float*)tmp);

  while (Size >= 16)
  {
    _mm_store_ps((float*)d, r);

    d += 16;
    Size -= 16;
  }

  while (Size > 0)
  {
    *d++ = DoubleWord >> (f * 8);
    f = (f + 1) % 4;
    Size--;
  }
}

void __loom_memset_doubleword_cpu(LPVOID To, DWORD DoubleWord, UINT64 Size)
{
  LOOM_STACK()

  if (To == nullptr)
    return;

  LPBYTE d = (LPBYTE)To;
  UINT8 f = 0;

  while (Size-- > 0)
  {
    *d++ = DoubleWord >> (f * 8);
    f = (f + 1) % 4;
  }
}

LOOM_CORE_ABI void LoomMemSetDoubleWord(LPVOID To, DWORD DoubleWord, UINT64 Size)
{
  LOOM_STACK()
  loom_mem_simd_memset_doubleword(To, DoubleWord, Size);
}

__attribute__((target("avx"))) void __loom_memset_quadword_avx(LPVOID To, QWORD QuadWord, UINT64 Size)
{
  LOOM_STACK()

  if (To == nullptr)
    return;

  LPBYTE d = (LPBYTE)To;
  UINT8 f = 0;

  while (Size > 0)
  {
    if ((UINT64)d % 32 == 0)
      break;

    *d++ = QuadWord >> (f * 8);
    f = (f + 1) % 8;
    Size--;
  }

  __attribute__((aligned(32))) BYTE tmp[32];
  for (UINT8 i = 0; i < 32; i++)
  {
    tmp[i] = QuadWord >> (f * 8);
    f = (f + 1) % 8;
  }
  __m256 r = _mm256_load_ps((const float*)tmp);

  while (Size >= 32)
  {
    _mm256_store_ps((float*)d, r);

    d += 32;
    Size -= 32;
  }

  if (Size >= 16)
  {
    __m128 r2 = _mm256_castps256_ps128(r);
    _mm_store_ps((float*)d, r2);

    d += 16;
    Size -= 16;
  }

  while (Size > 0)
  {
    *d++ = QuadWord >> (f * 8);
    f = (f + 1) % 8;
    Size--;
  }
}

__attribute__((target("sse2"))) void __loom_memset_quadword_sse2(LPVOID To, QWORD QuadWord, UINT64 Size)
{
  LOOM_STACK()

  if (To == nullptr)
    return;

  LPBYTE d = (LPBYTE)To;
  UINT8 f = 0;

  while (Size > 0)
  {
    if ((UINT64)d % 16 == 0)
      break;

    *d++ = QuadWord >> (f * 8);
    f = (f + 1) % 8;
    Size--;
  }

  __attribute__((aligned(16))) BYTE tmp[16];
  for (UINT8 i = 0; i < 16; i++)
  {
    tmp[i] = QuadWord >> (f * 8);
    f = (f + 1) % 8;
  }
  __m128 r = _mm_load_ps((const float*)tmp);

  while (Size >= 16)
  {
    _mm_store_ps((float*)d, r);

    d += 16;
    Size -= 16;
  }

  while (Size > 0)
  {
    *d++ = QuadWord >> (f * 8);
    f = (f + 1) % 8;
    Size--;
  }
}

void __loom_memset_quadword_cpu(LPVOID To, QWORD QuadWord, UINT64 Size)
{
  LOOM_STACK()

  if (To == nullptr)
    return;

  LPBYTE d = (LPBYTE)To;
  UINT8 f = 0;

  while (Size-- > 0)
  {
    *d++ = QuadWord >> (f * 8);
    f = (f + 1) % 8;
  }
}

LOOM_CORE_ABI void LoomMemSetQuadWord(LPVOID To, QWORD QuadWord, UINT64 Size)
{
  LOOM_STACK()
  loom_mem_simd_memset_quadword(To, QuadWord, Size);
}

LOOM_CORE_ABI LPVOID memcpy(LPVOID Dest, LPCVOID Source, UINT64 Size)
{
  LOOM_STACK()
  __loom_memcopy_ltr_cpu(Dest, Source, Size);
  return Dest;
}

LOOM_CORE_ABI LPVOID memmove(LPVOID Dest, LPCVOID Source, UINT64 Size)
{
  LOOM_STACK()
  if (Dest < Source)
    __loom_memcopy_ltr_cpu(Dest, Source, Size);
  else
    __loom_memcopy_ltr_cpu(Dest, Source, Size);
  return Dest;
}

LOOM_CORE_ABI LPVOID memset(LPVOID Dest, INT32 Byte, UINT64 Size)
{
  LOOM_STACK()
  __loom_memset_cpu(Dest, (BYTE)Byte, Size);
  return Dest;
}

LOOM_CORE_ABI void LoomInitMem(LoomProcSupport* LPS)
{
  if (LPS->AVX.AVX)
  {
    loom_mem_simd_memcopy_ltr = __loom_memcopy_ltr_avx;
    loom_mem_simd_memcopy_rtl = __loom_memcopy_rtl_avx;
    loom_mem_simd_memset = __loom_memset_avx;
    loom_mem_simd_memset_word = __loom_memset_word_avx;
    loom_mem_simd_memset_doubleword = __loom_memset_doubleword_avx;
    loom_mem_simd_memset_quadword = __loom_memset_quadword_avx;
  }
  else if (LPS->SSE.SSE2)
  {
    loom_mem_simd_memcopy_ltr = __loom_memcopy_ltr_sse2;
    loom_mem_simd_memcopy_rtl = __loom_memcopy_rtl_sse2;
    loom_mem_simd_memset = __loom_memset_sse2;
    loom_mem_simd_memset_word = __loom_memset_word_sse2;
    loom_mem_simd_memset_doubleword = __loom_memset_doubleword_sse2;
    loom_mem_simd_memset_quadword = __loom_memset_quadword_sse2;
  }
  else
  {
    loom_mem_simd_memcopy_ltr = __loom_memcopy_ltr_cpu;
    loom_mem_simd_memcopy_rtl = __loom_memcopy_rtl_cpu;
    loom_mem_simd_memset = __loom_memset_cpu;
    loom_mem_simd_memset_word = __loom_memset_word_cpu;
    loom_mem_simd_memset_doubleword = __loom_memset_doubleword_cpu;
    loom_mem_simd_memset_quadword = __loom_memset_quadword_cpu;
  }
}