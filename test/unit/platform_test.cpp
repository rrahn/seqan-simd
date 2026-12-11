// SPDX-FileCopyrightText: 2026 René Rahn
// SPDX-License-Identifier: BSD-3-Clause

#include <gtest/gtest.h>

#include <seqan/simd/platform.hpp>

TEST(platform, version)
{
    EXPECT_EQ(SEQAN_SIMD_VERSION,
              SEQAN_SIMD_VERSION_MAJOR * 10000 + SEQAN_SIMD_VERSION_MINOR * 100 + SEQAN_SIMD_VERSION_PATCH);
}

TEST(platform, cplusplus)
{
    EXPECT_GE(SEQAN_SIMD_CPLUSPLUS, 202002L);
}
