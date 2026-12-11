// SPDX-FileCopyrightText: 2006-2026 Knut Reinert & Freie Universität Berlin
// SPDX-FileCopyrightText: 2016-2026 Knut Reinert & MPI für molekulare Genetik
// SPDX-License-Identifier: BSD-3-Clause

// load_store_wider_than_native passes vectors wider than the enabled ISA by value; that only changes the ABI across
// translation units, so the warning is irrelevant here.
#pragma GCC diagnostic ignored "-Wpsabi"

#include <gtest/gtest.h>

#include <array>
#include <cstddef>
#include <cstring>
#include <iostream>
#include <numeric>

#include <seqan/simd/algorithm.hpp>
#include <seqan/simd/simd.hpp>
#include <seqan/simd/test/backend.hpp>
#include <seqan/simd/test/simd_utility.hpp>
#include <seqan/simd/test/type_list.hpp>

TEST(simd_algorithm, fill)
{
    using simd_type = seqan::simd::test::simd_type_t<int16_t, 8>;

    simd_type expect{};
    for (size_t i = 0; i < seqan::simd::simd_traits<simd_type>::length; ++i)
        expect[i] = 4;

    constexpr simd_type result = seqan::simd::fill<simd_type>(4);
    SIMD_EQ(result, expect);
}

TEST(simd_algorithm, iota)
{
    using simd_type = seqan::simd::test::simd_type_t<int16_t, 8>;

    simd_type expect{};
    for (size_t i = 0; i < seqan::simd::simd_traits<simd_type>::length; ++i)
        expect[i] = i;

    constexpr simd_type result = seqan::simd::iota<simd_type>(0);
    SIMD_EQ(result, expect);
}

TEST(simd_algorithm, transpose)
{
    using simd_t = seqan::simd::test::simd_type_t<uint8_t>;

    if constexpr (seqan::simd::simd_traits<simd_t>::length > 1)
    {
        std::array<simd_t, seqan::simd::simd_traits<simd_t>::length> matrix;

        for (size_t i = 0; i < matrix.size(); ++i)
            matrix[i] = seqan::simd::iota<simd_t>(0);

        seqan::simd::transpose(matrix);

        for (size_t i = 0; i < matrix.size(); ++i)
            SIMD_EQ(matrix[i], seqan::simd::fill<simd_t>(i));
    }
}

//-----------------------------------------------------------------------------
// Algorithm load and store
//-----------------------------------------------------------------------------

template <typename simd_t>
struct simd_algorithm_memory : ::testing::Test
{
    using scalar_t = typename seqan::simd::simd_traits<simd_t>::scalar_type;

    void SetUp()
    {
        memory.resize(100);
        std::iota(memory.begin(), memory.end(), 0);
    }

    std::vector<scalar_t> memory;
};

using simd_memory_types = ::testing::Types<seqan::simd::test::simd_type_t<int8_t>,
                                           seqan::simd::test::simd_type_t<uint8_t>,
                                           seqan::simd::test::simd_type_t<int16_t>,
                                           seqan::simd::test::simd_type_t<uint16_t>,
                                           seqan::simd::test::simd_type_t<int32_t>,
                                           seqan::simd::test::simd_type_t<uint32_t>,
                                           seqan::simd::test::simd_type_t<int64_t>,
                                           seqan::simd::test::simd_type_t<uint64_t>>;

TYPED_TEST_SUITE(simd_algorithm_memory, simd_memory_types, );

TYPED_TEST(simd_algorithm_memory, load)
{
    SIMD_EQ(seqan::simd::load<TypeParam>(this->memory.data()), seqan::simd::iota<TypeParam>(0));
    SIMD_EQ(seqan::simd::load<TypeParam>(this->memory.data() + 10), seqan::simd::iota<TypeParam>(10));
}

TYPED_TEST(simd_algorithm_memory, store)
{
    constexpr size_t length = seqan::simd::simd_traits<TypeParam>::length;

    std::vector<typename TestFixture::scalar_t> out_memory(length);
    seqan::simd::store(out_memory.data(), seqan::simd::iota<TypeParam>(0));

    for (size_t i = 0; i < length; ++i)
        EXPECT_EQ(static_cast<size_t>(out_memory[i]), i);
}

TEST(simd_algorithm, load_store_wider_than_native)
{
    using simd_t = seqan::simd::test::simd_type_t<int8_t, 64>;

    std::array<int8_t, 64> memory{};
    std::iota(memory.begin(), memory.end(), 0);
    SIMD_EQ(seqan::simd::load<simd_t>(memory.data()), seqan::simd::iota<simd_t>(0));

    std::array<int8_t, 64> out_memory{};
    seqan::simd::store(out_memory.data(), seqan::simd::iota<simd_t>(0));
    EXPECT_EQ(out_memory, memory);
}

TEST(simd_algorithm, load_store_unaligned)
{
    using simd_t = seqan::simd::test::simd_type_t<int32_t>;
    constexpr size_t length = seqan::simd::simd_traits<simd_t>::length;

    alignas(64) std::array<std::byte, length * sizeof(int32_t) + 1> buffer{};
    std::byte * unaligned = buffer.data() + 1;
    for (size_t i = 0; i < length; ++i)
    {
        int32_t const value = static_cast<int32_t>(i + 3);
        std::memcpy(unaligned + i * sizeof(int32_t), &value, sizeof(int32_t));
    }
    SIMD_EQ(seqan::simd::load<simd_t>(unaligned), seqan::simd::iota<simd_t>(3));

    std::array<std::byte, length * sizeof(int32_t) + 1> out_buffer{};
    seqan::simd::store(out_buffer.data() + 1, seqan::simd::iota<simd_t>(3));
    EXPECT_EQ(out_buffer, buffer);
}

//-----------------------------------------------------------------------------
// Algorithm extract
//-----------------------------------------------------------------------------

template <typename simd_t>
struct simd_algorithm_extract : ::testing::Test
{
    static constexpr size_t simd_length = seqan::simd::simd_traits<simd_t>::length;
};

using simd_extract_types = ::testing::Types<seqan::simd::test::simd_type_t<uint8_t>,
                                            seqan::simd::test::simd_type_t<uint16_t>,
                                            seqan::simd::test::simd_type_t<int32_t>,
                                            seqan::simd::test::simd_type_t<int64_t>>;
TYPED_TEST_SUITE(simd_algorithm_extract, simd_extract_types, );

TYPED_TEST(simd_algorithm_extract, extract_half)
{
    TypeParam vec = seqan::simd::iota<TypeParam>(0);

    // + 1 needed for emulated types without arch specification (simd length = 1).
    for (size_t idx = 0; idx < (TestFixture::simd_length + 1) / 2; ++idx)
    {
        EXPECT_EQ(seqan::simd::detail::extract_half<0>(vec)[idx], vec[idx]);
        EXPECT_EQ(seqan::simd::detail::extract_half<1>(vec)[idx], vec[idx + TestFixture::simd_length / 2]);
    }
}

TYPED_TEST(simd_algorithm_extract, extract_quarter)
{
    TypeParam vec = seqan::simd::iota<TypeParam>(0);

    // + 1 needed for emulated types without arch specification (simd length = 1).
    for (size_t idx = 0; idx < (TestFixture::simd_length + 1) / 4; ++idx)
    {
        EXPECT_EQ(seqan::simd::detail::extract_quarter<0>(vec)[idx], vec[idx + TestFixture::simd_length / 4 * 0]);
        EXPECT_EQ(seqan::simd::detail::extract_quarter<1>(vec)[idx], vec[idx + TestFixture::simd_length / 4 * 1]);
        EXPECT_EQ(seqan::simd::detail::extract_quarter<2>(vec)[idx], vec[idx + TestFixture::simd_length / 4 * 2]);
        EXPECT_EQ(seqan::simd::detail::extract_quarter<3>(vec)[idx], vec[idx + TestFixture::simd_length / 4 * 3]);
    }
}

TYPED_TEST(simd_algorithm_extract, extract_eighth)
{
    TypeParam vec = seqan::simd::iota<TypeParam>(0);

    // + 1 needed for emulated types without arch specification (simd length = 1).
    for (size_t idx = 0; idx < (TestFixture::simd_length + 1) / 8; ++idx)
    {
        EXPECT_EQ(seqan::simd::detail::extract_eighth<0>(vec)[idx], vec[idx + TestFixture::simd_length / 8 * 0]);
        EXPECT_EQ(seqan::simd::detail::extract_eighth<1>(vec)[idx], vec[idx + TestFixture::simd_length / 8 * 1]);
        EXPECT_EQ(seqan::simd::detail::extract_eighth<2>(vec)[idx], vec[idx + TestFixture::simd_length / 8 * 2]);
        EXPECT_EQ(seqan::simd::detail::extract_eighth<3>(vec)[idx], vec[idx + TestFixture::simd_length / 8 * 3]);
        EXPECT_EQ(seqan::simd::detail::extract_eighth<4>(vec)[idx], vec[idx + TestFixture::simd_length / 8 * 4]);
        EXPECT_EQ(seqan::simd::detail::extract_eighth<5>(vec)[idx], vec[idx + TestFixture::simd_length / 8 * 5]);
        EXPECT_EQ(seqan::simd::detail::extract_eighth<6>(vec)[idx], vec[idx + TestFixture::simd_length / 8 * 6]);
        EXPECT_EQ(seqan::simd::detail::extract_eighth<7>(vec)[idx], vec[idx + TestFixture::simd_length / 8 * 7]);
    }
}

TEST(simd_algorithm, extract_from_shorter_vector_returns_source)
{
    using int8x1_t = seqan::simd::test::simd_type_t<int8_t, 1>;
    int8x1_t vec{7};

    EXPECT_EQ(seqan::simd::detail::extract_half<1>(vec)[0], 7);
    EXPECT_EQ(seqan::simd::detail::extract_quarter<3>(vec)[0], 7);
    EXPECT_EQ(seqan::simd::detail::extract_eighth<7>(vec)[0], 7);
}

//-----------------------------------------------------------------------------
// Algorithm upcast
//-----------------------------------------------------------------------------

template <typename t>
class simd_algorithm_upcast : public ::testing::Test
{
public:
    static constexpr auto target_list_signed()
    {
        if constexpr (sizeof(t) == 1)
            return type_list_signed_8{};
        else if constexpr (sizeof(t) == 2)
            return type_list_signed_16{};
        else
            return type_list_signed_32{};
    }

    static constexpr auto target_list_unsigned()
    {
        if constexpr (sizeof(t) == 1)
            return type_list_unsigned_8{};
        else if constexpr (sizeof(t) == 2)
            return type_list_unsigned_16{};
        else
            return type_list_unsigned_32{};
    }

    using target_list_signed_t = decltype(target_list_signed());
    using target_list_unsigned_t = decltype(target_list_unsigned());

    using type_list_signed_8 = seqan::simd::test::type_list<int8_t, int16_t, int32_t, int64_t>;
    using type_list_signed_16 = seqan::simd::test::type_list<int16_t, int32_t, int64_t>;
    using type_list_signed_32 = seqan::simd::test::type_list<int32_t, int64_t>;

    using type_list_unsigned_8 = seqan::simd::test::type_list<uint8_t, uint16_t, uint32_t, uint64_t>;
    using type_list_unsigned_16 = seqan::simd::test::type_list<uint16_t, uint32_t, uint64_t>;
    using type_list_unsigned_32 = seqan::simd::test::type_list<uint32_t, uint64_t>;
};

using upcast_test_types = ::testing::Types<int8_t, uint8_t, int16_t, uint16_t, int32_t, uint32_t>;
TYPED_TEST_SUITE(simd_algorithm_upcast, upcast_test_types, );

TYPED_TEST(simd_algorithm_upcast, signed)
{
    using list = typename TestFixture::target_list_signed_t;

    seqan::simd::test::for_each<list>(
        [](auto type_id)
        {
            using target_type = typename decltype(type_id)::type;
            using src_simd_t = seqan::simd::test::simd_type_t<TypeParam>;
            using target_simd_t = seqan::simd::test::simd_type_t<target_type>;

            src_simd_t s = seqan::simd::fill<src_simd_t>(-10);
            target_simd_t t = seqan::simd::upcast<target_simd_t>(s);

            // Need to compare elementwise since the simd types are not equal and not comparable with `SIMD_EQ`.
            for (size_t i = 0; i < seqan::simd::simd_traits<target_simd_t>::length; ++i)
                EXPECT_EQ(t[i], static_cast<target_type>(static_cast<TypeParam>(-10)));
        });
}

TYPED_TEST(simd_algorithm_upcast, unsigned)
{
    using list = typename TestFixture::target_list_unsigned_t;

    seqan::simd::test::for_each<list>(
        [](auto type_id)
        {
            using target_type = typename decltype(type_id)::type;
            using src_simd_t = seqan::simd::test::simd_type_t<TypeParam>;
            using target_simd_t = seqan::simd::test::simd_type_t<target_type>;

            src_simd_t s = seqan::simd::fill<src_simd_t>(-10);
            target_simd_t t = seqan::simd::upcast<target_simd_t>(s);

            // Need to compare elementwise since the simd types are not equal and not comparable with `SIMD_EQ`.
            for (size_t i = 0; i < seqan::simd::simd_traits<target_simd_t>::length; ++i)
                EXPECT_EQ(t[i], static_cast<target_type>(static_cast<TypeParam>(-10)));
        });
}

TEST(simd_algorithm, upcast_into_narrower_vector)
{
    using int8x16_t = seqan::simd::test::simd_type_t<int8_t, 16>;
    using int16x4_t = seqan::simd::test::simd_type_t<int16_t, 4>;

    int8x16_t src = seqan::simd::iota<int8x16_t>(-2);
    int16x4_t dst = seqan::simd::upcast<int16x4_t>(src);

    for (size_t i = 0; i < 4; ++i)
        EXPECT_EQ(dst[i], static_cast<int16_t>(i) - 2);
}
