//===-- floattihf.c - Implement __floattihf -------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// This file implements __floattihf for the compiler_rt library.
//
//===----------------------------------------------------------------------===//

#include "int_lib.h"

#if defined(CRT_HAS_128BIT) && defined(COMPILER_RT_HAS_FLOAT16)

#define SRC_I128
#define DST_HALF
#include "int_to_fp_impl.inc"

// Returns: convert a to a _Float16, rounding toward even.

// Assumption: _Float16 is an IEEE 16 bit floating point type
//             ti_int is a 128 bit integral type

// seee eemm mmmm mmmm

// The largest finite _Float16 is 65504; anything at or above 65520 (the
// midpoint to the next, unrepresentable, power of two) rounds to infinity.
// int_to_fp_impl.inc does not handle exponent overflow, so saturate here.
COMPILER_RT_ABI _Float16 __floattihf(ti_int a) {
  const tu_int mag = a < 0 ? -(tu_int)a : (tu_int)a;
  if (mag >= 65520)
    return a < 0 ? -__builtin_inff16() : __builtin_inff16();
  return __floatXiYf__(a);
}

#endif // CRT_HAS_128BIT && COMPILER_RT_HAS_FLOAT16
