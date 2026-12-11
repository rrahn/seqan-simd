// SPDX-FileCopyrightText: 2026 René Rahn
// SPDX-License-Identifier: BSD-3-Clause

#include <gtest/gtest.h>

#include <seqan/simd/platform.hpp>

// The consumer does not request a C++ standard, it must be propagated by the seqan::simd target.
TEST(consumer, cxx_standard_propagated)
{
    EXPECT_GE(SEQAN_SIMD_CPLUSPLUS, 202002L);
}
