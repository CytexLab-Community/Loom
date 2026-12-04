// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include "str.hpp"
#include "immintrin.h"
#include "mem.hpp"
#include "mmintrin.h"
#include "stack.hpp"

typedef UINT64 (*loom_str_simd_strlen_t)(LPCVOID Str);
typedef BOOL (*loom_str_simd_strcmp_t)(LPCVOID Str1, LPCVOID Str2, UINT64 Size);

loom_str_simd_strlen_t loom_str_simd_strlen;
loom_str_simd_strcmp_t loom_str_simd_strcmp;

__attribute__((target("avx2"))) UINT64 __loom_strlen_avx2(LPCVOID Str)
{
  LOOM_STACK()

  if (Str == nullptr)
    return 0;

  LPCBYTE s = (LPCBYTE)Str;
  LPCBYTE p = s;

  __m256i zero = _mm256_setzero_si256();

  while ((UINT64)s % 32 != 0)
    if (*s++ == 0)
      return s - p;

  while (true)
  {
    __m256i r2 = _mm256_load_si256((const __m256i*)s);
    __m256h r3 = _mm256_cmpeq_epi8(r2, zero);
    UINT32 res = _mm256_movemask_epi8(r3);

    if (res != 0)
      break;

    s += 32;
  }

  while (true)
  {
    __m128i zero_2 = _mm256_castsi256_si128(zero);
    __m128i r2 = _mm_load_si128((const __m128i*)s);
    __m128i r3 = _mm_cmpeq_epi8(r2, zero_2);
    UINT32 res = _mm_movemask_epi8(r3);

    if (res != 0)
      break;

    s += 16;
  }

  while (*s != 0)
    s++;

  return s - p;
}

__attribute((target("sse2"))) UINT64 __loom_strlen_sse2(LPCVOID Str)
{
  LOOM_STACK()

  if (Str == nullptr)
    return 0;

  LPCBYTE s = (LPCBYTE)Str;
  LPCBYTE p = s;

  __m128i zero = _mm_setzero_si128();

  while ((UINT64)s % 16 != 0)
    if (*s == 0)
      return s - p;

  while (true)
  {
    __m128i r2 = _mm_load_si128((const __m128i*)Str);
    __m128i r3 = _mm_cmpeq_epi8(zero, r2);
    UINT32 res = _mm_movemask_epi8(r3);

    if (res != 0)
      break;

    s += 32;
  }

  while (*s != 0)
    s++;

  return s - p;
}

UINT64 __loom_strlen_cpu(LPCVOID Str)
{
  LOOM_STACK()

  if (Str == nullptr)
    return 0;

  LPCBYTE s = (LPCBYTE)Str;
  LPCBYTE p = s;

  while (*s != 0)
    s++;

  return s - p;
}

__attribute__((target("avx2"))) BOOL __loom_strcmp_avx2(LPCVOID Str1, LPCVOID Str2, UINT64 Size)
{
  LOOM_STACK()

  if (Str1 == nullptr || Str2 == nullptr)
    return false;

  LPCBYTE s1 = (LPCBYTE)Str1;
  LPCBYTE s2 = (LPCBYTE)Str2;

  while (Size > 0)
  {
    if ((UINT64)s1 % 32 == 0)
      break;

    if (*s1 != *s2)
      return false;

    s1++;
    s2++;
    Size--;
  }

  if ((UINT64)s2 % 32 != 0)
    goto loom_strcmp_un_avx2;

  while (Size >= 32)
  {
    __m256i r1 = _mm256_load_si256((const __m256i*)s1);
    __m256i r2 = _mm256_load_si256((const __m256i*)s2);
    __m256i r3 = _mm256_cmpeq_epi8(r1, r2);
    UINT32 res = _mm256_movemask_epi8(r3);

    if (res != 0)
      return false;

    s1 += 32;
    s2 += 32;
    Size -= 32;
  }

  if (Size >= 16)
  {
    __m128i r1 = _mm_load_si128((const __m128i*)s1);
    __m128i r2 = _mm_load_si128((const __m128i*)s2);
    __m128i r3 = _mm_cmpeq_epi8(r1, r2);
    UINT32 res = _mm_movemask_epi8(r3);

    if (res != 0)
      return false;
  }

  while (Size > 0)
  {
    if (*s1 != *s2)
      return false;

    s1++;
    s2++;
    Size--;
  }

  return true;

loom_strcmp_un_avx2:
  while (Size >= 32)
  {
    __m256i r1 = _mm256_load_si256((const __m256i*)s1);
    __m256i r2 = _mm256_loadu_si256((const __m256i*)s2);
    __m256i r3 = _mm256_cmpeq_epi8(r1, r2);
    UINT32 res = _mm256_movemask_epi8(r3);

    if (res != 0)
      return false;

    s1 += 32;
    s2 += 32;
    Size -= 32;
  }

  if (Size >= 16)
  {
    __m128i r1 = _mm_load_si128((const __m128i*)s1);
    __m128i r2 = _mm_loadu_si128((const __m128i*)s2);
    __m128i r3 = _mm_cmpeq_epi8(r1, r2);
    UINT32 res = _mm_movemask_epi8(r3);

    if (res != 0)
      return false;

    s1 += 16;
    s2 += 16;
    Size -= 16;
  }

  while (Size > 0)
  {
    if (*s1 != *s2)
      return false;

    s1++;
    s2++;
    Size--;
  }

  return true;
}

__attribute__((target("sse2"))) BOOL __loom_strcmp_sse2(LPCVOID Str1, LPCVOID Str2, UINT64 Size)
{
  LOOM_STACK()

  if (Str1 == nullptr || Str2 == nullptr)
    return false;

  LPCBYTE s1 = (LPCBYTE)Str1;
  LPCBYTE s2 = (LPCBYTE)Str2;

  while (Size > 0)
  {
    if ((UINT64)s1 % 16 == 0)
      break;

    if (*s1 != *s2)
      return false;

    s1++;
    s2++;
    Size--;
  }

  if ((UINT64)s2 % 16 != 0)
    goto loom_strcmp_un_sse2;

  while (Size >= 16)
  {
    __m128i r1 = _mm_load_si128((const __m128i*)s1);
    __m128i r2 = _mm_load_si128((const __m128i*)s2);
    __m128i r3 = _mm_cmpeq_epi8(r1, r2);
    UINT32 res = _mm_movemask_epi8(r3);

    if (res != 0)
      return false;

    s1 += 16;
    s2 += 16;
    Size -= 16;
  }

  while (Size > 0)
  {
    if (*s1 != *s2)
      return false;

    s1++;
    s2++;
    Size--;
  }

loom_strcmp_un_sse2:
  while (Size >= 16)
  {
    __m128i r1 = _mm_load_si128((const __m128i*)s1);
    __m128i r2 = _mm_loadu_si128((const __m128i*)s2);
    __m128i r3 = _mm_cmpeq_epi8(r1, r2);
    UINT32 res = _mm_movemask_epi8(r3);

    if (res != 0)
      return false;

    s1 += 16;
    s2 += 16;
    Size -= 16;
  }

  while (Size > 0)
  {
    if (*s1 != *s2)
      return false;

    s1++;
    s2++;
    Size--;
  }

  return true;
}

BOOL __loom_strcmp_cpu(LPCVOID Str1, LPCVOID Str2, UINT64 Size)
{
  LOOM_STACK()

  if (Str1 == nullptr || Str2 == nullptr)
    return false;

  LPCBYTE s1 = (LPCBYTE)Str1;
  LPCBYTE s2 = (LPCBYTE)Str2;

  while (Size-- > 0)
    if (*s1++ != *s2++)
      return false;

  return true;
}

LOOM_CORE_ABI UINT64 LoomStrLenU8(LPCCHAR Str)
{
  LOOM_STACK()
  return loom_str_simd_strlen(Str);
}

LOOM_CORE_ABI UINT64 LoomStrLenU16(LPCWCHAR Str)
{
  LOOM_STACK()
  return loom_str_simd_strlen(Str);
}

LOOM_CORE_ABI UINT64 LoomStrLenU32(LPCUCHAR Str)
{
  LOOM_STACK()
  return loom_str_simd_strlen(Str);
}

LOOM_CORE_ABI void LoomStrCopyU8(LPCHAR To, LPCCHAR From)
{
  LOOM_STACK()
  UINT64 size = loom_str_simd_strlen(From);
  LoomMemCopy(To, From, size);
}

LOOM_CORE_ABI void LoomStrCopyU16(LPWCHAR To, LPCWCHAR From)
{
  LOOM_STACK()
  UINT64 size = loom_str_simd_strlen(From);
  LoomMemCopy(To, From, size);
}

LOOM_CORE_ABI void LoomStrCopyU32(LPUCHAR To, LPCUCHAR From)
{
  LOOM_STACK()
  UINT64 size = loom_str_simd_strlen(From);
  LoomMemCopy(To, From, size);
}

LOOM_CORE_ABI void LoomStrSetU8(LPCHAR To, CHAR Sym)
{
  LOOM_STACK()
  UINT64 size = loom_str_simd_strlen(To);
  LoomMemSet(To, Sym, size);
}

LOOM_CORE_ABI void LoomStrSetU16(LPWCHAR To, WCHAR Sym)
{
  LOOM_STACK()
  UINT64 size = loom_str_simd_strlen(To);
  LoomMemSetWord(To, Sym, size);
}

LOOM_CORE_ABI void LoomStrSetU32(LPUCHAR To, UCHAR Sym)
{
  LOOM_STACK()
  UINT64 size = loom_str_simd_strlen(To);
  LoomMemSetDoubleWord(To, Sym, size);
}

LOOM_CORE_ABI BOOL LoomStrCmpU8(LPCCHAR Str1, LPCCHAR Str2)
{
  LOOM_STACK()
  UINT64 size1 = loom_str_simd_strlen(Str1);
  UINT64 size2 = loom_str_simd_strlen(Str2);
  UINT64 out_size = size1 < size2 ? size1 : size2;
  return loom_str_simd_strcmp(Str1, Str2, out_size);
}

LOOM_CORE_ABI BOOL LoomStrCmpU16(LPCWCHAR Str1, LPCWCHAR Str2)
{
  LOOM_STACK()
  UINT64 size1 = loom_str_simd_strlen(Str1);
  UINT64 size2 = loom_str_simd_strlen(Str2);
  UINT64 out_size = size1 < size2 ? size1 : size2;
  return loom_str_simd_strcmp(Str1, Str2, out_size);
}

LOOM_CORE_ABI BOOL LoomStrCmpU32(LPCUCHAR Str1, LPCUCHAR Str2)
{
  LOOM_STACK()
  UINT64 size1 = loom_str_simd_strlen(Str1);
  UINT64 size2 = loom_str_simd_strlen(Str2);
  UINT64 out_size = size1 < size2 ? size1 : size2;
  return loom_str_simd_strcmp(Str1, Str2, out_size);
}

LOOM_CORE_ABI LPCCHAR LoomStrStrU8(LPCCHAR Where, LPCCHAR What)
{
  LOOM_STACK()

  UINT64 what_size = loom_str_simd_strlen(What);
  UINT64 where_size = loom_str_simd_strlen(Where);

  if (what_size > where_size)
    return nullptr;

  for (UINT64 i = 0; i < where_size - what_size; i++)
  {
    BOOL res = loom_str_simd_strcmp(Where + i, What, what_size);
    if (res == true)
      return Where + i;
  }

  return nullptr;
}

LOOM_CORE_ABI LPCWCHAR LoomStrStrU16(LPCWCHAR Where, LPCWCHAR What)
{
  LOOM_STACK()

  UINT64 what_size = loom_str_simd_strlen(What);
  UINT64 where_size = loom_str_simd_strlen(Where);

  if (what_size > where_size)
    return nullptr;

  for (UINT64 i = 0; i < where_size - what_size; i++)
  {
    BOOL res = loom_str_simd_strcmp(Where + i, What, what_size);
    if (res == true)
      return Where + i;
  }

  return nullptr;
}

LOOM_CORE_ABI LPCUCHAR LoomStrStrU32(LPCUCHAR Where, LPCUCHAR What)
{
  LOOM_STACK()

  UINT64 what_size = loom_str_simd_strlen(What);
  UINT64 where_size = loom_str_simd_strlen(Where);

  if (what_size > where_size)
    return nullptr;

  for (UINT64 i = 0; i < where_size - what_size; i++)
  {
    BOOL res = loom_str_simd_strcmp(Where + i, What, what_size);
    if (res == true)
      return Where + i;
  }

  return nullptr;
}

LOOM_CORE_ABI void LoomInitStr(LoomProcSupport* LPS)
{
  if (LPS->AVX.AVX2)
  {
    loom_str_simd_strlen = __loom_strlen_avx2;
    loom_str_simd_strcmp = __loom_strcmp_avx2;
  }
  else if (LPS->SSE.SSE2)
  {
    loom_str_simd_strlen = __loom_strlen_sse2;
    loom_str_simd_strcmp = __loom_strcmp_sse2;
  }
  else
  {
    loom_str_simd_strlen = __loom_strlen_cpu;
    loom_str_simd_strcmp = __loom_strcmp_cpu;
  }
}