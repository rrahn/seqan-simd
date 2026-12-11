// SPDX-FileCopyrightText: 2026 René Rahn
// SPDX-License-Identifier: BSD-3-Clause

#include <gtest/gtest.h>

#include <array>
#include <cstdint>
#include <limits>
#include <type_traits>
#include <utility>

#include <seqan/simd/algorithm.hpp>
#include <seqan/simd/concept.hpp>
#include <seqan/simd/scalar_backend.hpp>
#include <seqan/simd/simd.hpp>
#include <seqan/simd/test/simd_utility.hpp>

namespace
{

using int16x8_t = seqan::simd::simd_type_t<int16_t, 8, seqan::simd::scalar_backend>;

struct single_scalar_constructible
{
    explicit single_scalar_constructible(int16_t)
    {}
};

template <typename scalar_t, size_t length>
struct no_traits_backend
{
    using type = std::array<scalar_t, length>;
};

} // namespace

TEST(scalar_backend, models_simd_backend)
{
    EXPECT_TRUE((seqan::simd::simd_backend<seqan::simd::scalar_backend, int16_t, 8>));
    EXPECT_TRUE((seqan::simd::simd_backend<seqan::simd::scalar_backend, uint8_t, 1>));
    EXPECT_TRUE((seqan::simd::simd_backend<seqan::simd::detail::default_simd_backend, int16_t, 8>));
    EXPECT_FALSE((seqan::simd::simd_backend<no_traits_backend, int16_t, 8>));
}

TEST(scalar_backend, full_width_brace_initialisation)
{
    using seqan::simd::detail::brace_initialisable_from_n;

    EXPECT_TRUE((brace_initialisable_from_n<int16x8_t, int16_t>(std::make_index_sequence<8>{})));
    EXPECT_TRUE((brace_initialisable_from_n<single_scalar_constructible, int16_t>(std::make_index_sequence<1>{})));
    EXPECT_FALSE((brace_initialisable_from_n<single_scalar_constructible, int16_t>(std::make_index_sequence<8>{})));
}

TEST(scalar_backend, explicit_selection)
{
    EXPECT_TRUE((std::is_same_v<int16x8_t, seqan::simd::detail::scalar_vector<int16_t, 8>>));
    EXPECT_EQ((seqan::simd::detail::default_simd_length<int16_t, seqan::simd::scalar_backend>), 8u);
    EXPECT_EQ((seqan::simd::detail::default_simd_length<int64_t, seqan::simd::scalar_backend>), 2u);
}

TEST(scalar_backend, traits)
{
    using traits_t = seqan::simd::simd_traits<int16x8_t>;

    EXPECT_TRUE((std::is_same_v<traits_t::scalar_type, int16_t>));
    EXPECT_EQ(traits_t::length, 8u);
    EXPECT_EQ(traits_t::max_length, 16u);
    EXPECT_TRUE((std::is_same_v<traits_t::swizzle_type, seqan::simd::detail::scalar_vector<uint8_t, 16>>));
    EXPECT_TRUE((std::is_same_v<traits_t::rebind<uint16_t>, seqan::simd::detail::scalar_vector<uint16_t, 8>>));
}

TEST(scalar_backend, partial_initialisation_is_zero_filled)
{
    SIMD_EQ((int16x8_t{1, 2}), (int16x8_t{1, 2, 0, 0, 0, 0, 0, 0}));
    SIMD_EQ(int16x8_t{}, seqan::simd::fill<int16x8_t>(0));
}

TEST(scalar_backend, element_wise_arithmetic)
{
    int16x8_t a{1, 2, 3, 4, 5, 6, 7, 8};
    int16x8_t b = seqan::simd::fill<int16x8_t>(2);

    SIMD_EQ(a + b, (int16x8_t{3, 4, 5, 6, 7, 8, 9, 10}));
    SIMD_EQ(a - b, (int16x8_t{-1, 0, 1, 2, 3, 4, 5, 6}));
    SIMD_EQ(a * b, (int16x8_t{2, 4, 6, 8, 10, 12, 14, 16}));
    SIMD_EQ(a / b, (int16x8_t{0, 1, 1, 2, 2, 3, 3, 4}));
}

TEST(scalar_backend, comparison_returns_mask)
{
    using uint8x4_t = seqan::simd::simd_type_t<uint8_t, 4, seqan::simd::scalar_backend>;
    using mask_t = seqan::simd::simd_traits<uint8x4_t>::mask_type;

    uint8x4_t a{1, 200, 3, 4};
    uint8x4_t b{1, 2, 30, 4};

    EXPECT_TRUE((std::is_same_v<mask_t, seqan::simd::detail::scalar_vector<int8_t, 4>>));
    SIMD_EQ(a == b, (mask_t{-1, 0, 0, -1}));
    SIMD_EQ(a < b, (mask_t{0, 0, -1, 0}));
    SIMD_EQ(a >= b, (mask_t{-1, -1, 0, -1}));
}

TEST(scalar_backend, integral_arithmetic_wraps_around)
{
    using uint16x2_t = seqan::simd::simd_type_t<uint16_t, 2, seqan::simd::scalar_backend>;
    using int32x2_t = seqan::simd::simd_type_t<int32_t, 2, seqan::simd::scalar_backend>;
    constexpr int32_t max = std::numeric_limits<int32_t>::max();
    constexpr int32_t min = std::numeric_limits<int32_t>::min();

    // Constant evaluation rejects signed overflow, so these fail to compile if the arithmetic is not wrapping.
    constexpr uint16x2_t product = uint16x2_t{65535, 65535} * uint16x2_t{65535, 2};
    constexpr int32x2_t sum = int32x2_t{max, min} + int32x2_t{1, -1};
    constexpr int32x2_t difference = int32x2_t{min, max} - int32x2_t{1, -1};
    constexpr int32x2_t square = int32x2_t{max, min} * int32x2_t{max, min};

    SIMD_EQ(product, (uint16x2_t{1, 65534}));
    SIMD_EQ(sum, (int32x2_t{min, max}));
    SIMD_EQ(difference, (int32x2_t{max, min}));
    SIMD_EQ(square, (int32x2_t{1, 0}));
}

TEST(scalar_backend, iota_floating_point)
{
    using floatx4_t = seqan::simd::simd_type_t<float, 4, seqan::simd::scalar_backend>;

    constexpr floatx4_t result = seqan::simd::iota<floatx4_t>(0.5f);
    SIMD_EQ(result, (floatx4_t{0.5f, 1.5f, 2.5f, 3.5f}));
}
