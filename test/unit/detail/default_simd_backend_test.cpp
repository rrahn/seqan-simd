// SPDX-FileCopyrightText: 2006-2026 Knut Reinert & Freie Universität Berlin
// SPDX-FileCopyrightText: 2016-2026 Knut Reinert & MPI für molekulare Genetik
// SPDX-License-Identifier: BSD-3-Clause

#include <gtest/gtest.h>

#include <iostream>
#include <type_traits>

#include <seqan/simd/concept.hpp>
#include <seqan/simd/detail/builtin_simd.hpp>
#include <seqan/simd/detail/default_simd_backend.hpp>

TEST(default_simd_backend, test)
{
    EXPECT_TRUE((std::is_same_v<seqan::simd::detail::default_simd_backend<int16_t, 8>,
                                seqan::simd::detail::builtin_simd<int16_t, 8>>));
}

TEST(default_simd_backend, default_simd_max_length)
{
    EXPECT_EQ(seqan::simd::detail::default_simd_max_length<seqan::simd::detail::default_simd_backend>,
              seqan::simd::detail::default_simd_max_length<seqan::simd::detail::builtin_simd>);
    EXPECT_EQ((seqan::simd::detail::default_simd_length<int16_t, seqan::simd::detail::default_simd_backend>),
              (seqan::simd::detail::default_simd_length<int16_t, seqan::simd::detail::builtin_simd>));
}
