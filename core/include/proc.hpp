// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#pragma once

#include "types.hpp"

struct LoomProcSupportSSE
{
  BOOL SSE;
  BOOL SSE2;
  BOOL SSE3;
  BOOL SSSE3;
  BOOL SSE4_1;
  BOOL SSE4_2;
};

struct LoomProcSupportAVX_512
{
  BOOL AVX512F;
  BOOL AVX512DQ;
  BOOL AVX512IFMA;
  BOOL AVX512PF;
  BOOL AVX512ER;
  BOOL AVX512CD;
  BOOL AVX512BW;
  BOOL AVX512VL;
  BOOL AVX512VBMI;
  BOOL AVX512VBMI2;
  BOOL AVX512VNNI;
  BOOL AVX512BITALG;
  BOOL AVX512VPOPCNTDQ;
  BOOL AVX512VP2INTERSECT;
  BOOL AVX512FP16;
  BOOL AVX512BF16;
};

struct LoomProcSupportAVX
{
  BOOL AVX;
  BOOL AVX2;
  LoomProcSupportAVX_512 AVX_512;
};

struct LoomProcSupport
{
  LoomProcSupportSSE SSE;
  LoomProcSupportAVX AVX;
};