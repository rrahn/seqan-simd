// SPDX-FileCopyrightText: 2026 René Rahn
// SPDX-License-Identifier: BSD-3-Clause

/*!\file
 * \brief Provides seqan::simd::scalar_backend, a portable reference backend.
 */

#pragma once

#include <array>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <type_traits>

#include <seqan/simd/detail/default_simd_length.hpp>
#include <seqan/simd/simd_traits.hpp>

namespace seqan::simd::detail
{

//!\brief The signed integer type with the same size as `scalar_t`, used for comparison masks.
template <typename scalar_t>
using scalar_mask_t = std::conditional_t<
    sizeof(scalar_t) == 1,
    int8_t,
    std::conditional_t<sizeof(scalar_t) == 2, int16_t, std::conditional_t<sizeof(scalar_t) == 4, int32_t, int64_t>>>;

/*!\brief A fixed-size vector of scalars with element-wise operators, the vector type of seqan::simd::scalar_backend.
 * \ingroup utility_simd
 * \tparam scalar_t The scalar type.
 * \tparam length   The number of values.
 *
 * \details
 *
 * Mirrors the semantics of the builtin vector extensions: arithmetic is element-wise and comparisons return a mask
 * vector whose elements are `-1` (true) or `0` (false). It is an aggregate, so it can be brace-initialised from up to
 * `length` scalars, missing values are zero.
 */
template <typename scalar_t, size_t length>
struct scalar_vector
{
    //!\brief The values.
    std::array<scalar_t, length> values;

    //!\brief Returns the value at `index`.
    constexpr scalar_t & operator[](size_t const index) noexcept
    {
        return values[index];
    }

    //!\copydoc operator[]
    constexpr scalar_t const & operator[](size_t const index) const noexcept
    {
        return values[index];
    }

    //!\name Arithmetic operators

    /*!\brief Applies `op` with wrap-around semantics for integral types.
     *
     * Integral values are promoted to an unsigned type of at least the width of `unsigned`, so that neither integer
     * promotion to `int` nor signed overflow can cause undefined behaviour. The result is converted back modulo
     * 2^N, which matches the builtin vector types.
     */
    template <typename op_t>
    static constexpr scalar_t wrapping(scalar_t const a, scalar_t const b, op_t op) noexcept
    {
        if constexpr (std::is_integral_v<scalar_t>)
        {
            using unsigned_t = std::make_unsigned_t<std::common_type_t<scalar_t, unsigned>>;
            return static_cast<scalar_t>(op(static_cast<unsigned_t>(a), static_cast<unsigned_t>(b)));
        }
        else
        {
            return static_cast<scalar_t>(op(a, b));
        }
    }
    //!\{
    constexpr friend scalar_vector operator+(scalar_vector lhs, scalar_vector const & rhs) noexcept
    {
        return lhs += rhs;
    }

    constexpr friend scalar_vector operator-(scalar_vector lhs, scalar_vector const & rhs) noexcept
    {
        return lhs -= rhs;
    }

    constexpr friend scalar_vector operator*(scalar_vector lhs, scalar_vector const & rhs) noexcept
    {
        return lhs *= rhs;
    }

    constexpr friend scalar_vector operator/(scalar_vector lhs, scalar_vector const & rhs) noexcept
    {
        return lhs /= rhs;
    }

    constexpr scalar_vector & operator+=(scalar_vector const & rhs) noexcept
    {
        return apply(rhs,
                     [](scalar_t a, scalar_t b)
                     {
                         return wrapping(a, b, std::plus<>{});
                     });
    }

    constexpr scalar_vector & operator-=(scalar_vector const & rhs) noexcept
    {
        return apply(rhs,
                     [](scalar_t a, scalar_t b)
                     {
                         return wrapping(a, b, std::minus<>{});
                     });
    }

    constexpr scalar_vector & operator*=(scalar_vector const & rhs) noexcept
    {
        return apply(rhs,
                     [](scalar_t a, scalar_t b)
                     {
                         return wrapping(a, b, std::multiplies<>{});
                     });
    }

    constexpr scalar_vector & operator/=(scalar_vector const & rhs) noexcept
    {
        return apply(rhs,
                     [](scalar_t a, scalar_t b)
                     {
                         return a / b;
                     });
    }
    //!\}

    //!\name Comparison operators
    //!\brief Return a mask with `-1` where the comparison holds and `0` otherwise.
    //!\{
    constexpr friend auto operator==(scalar_vector const & lhs, scalar_vector const & rhs) noexcept
    {
        return compare(lhs,
                       rhs,
                       [](scalar_t a, scalar_t b)
                       {
                           return a == b;
                       });
    }

    constexpr friend auto operator!=(scalar_vector const & lhs, scalar_vector const & rhs) noexcept
    {
        return compare(lhs,
                       rhs,
                       [](scalar_t a, scalar_t b)
                       {
                           return a != b;
                       });
    }

    constexpr friend auto operator<(scalar_vector const & lhs, scalar_vector const & rhs) noexcept
    {
        return compare(lhs,
                       rhs,
                       [](scalar_t a, scalar_t b)
                       {
                           return a < b;
                       });
    }

    constexpr friend auto operator>(scalar_vector const & lhs, scalar_vector const & rhs) noexcept
    {
        return compare(lhs,
                       rhs,
                       [](scalar_t a, scalar_t b)
                       {
                           return a > b;
                       });
    }

    constexpr friend auto operator<=(scalar_vector const & lhs, scalar_vector const & rhs) noexcept
    {
        return compare(lhs,
                       rhs,
                       [](scalar_t a, scalar_t b)
                       {
                           return a <= b;
                       });
    }

    constexpr friend auto operator>=(scalar_vector const & lhs, scalar_vector const & rhs) noexcept
    {
        return compare(lhs,
                       rhs,
                       [](scalar_t a, scalar_t b)
                       {
                           return a >= b;
                       });
    }
    //!\}

private:
    template <typename fn_t>
    constexpr scalar_vector & apply(scalar_vector const & rhs, fn_t fn) noexcept
    {
        for (size_t i = 0; i < length; ++i)
            values[i] = static_cast<scalar_t>(fn(values[i], rhs.values[i]));
        return *this;
    }

    template <typename fn_t>
    static constexpr scalar_vector<scalar_mask_t<scalar_t>, length>
    compare(scalar_vector const & lhs, scalar_vector const & rhs, fn_t fn) noexcept
    {
        scalar_vector<scalar_mask_t<scalar_t>, length> mask{};
        for (size_t i = 0; i < length; ++i)
            mask[i] = fn(lhs.values[i], rhs.values[i]) ? -1 : 0;
        return mask;
    }
};

} // namespace seqan::simd::detail

namespace seqan::simd
{

/*!\brief A portable SIMD backend that stores the values in an array and loops over them.
 * \ingroup utility_simd
 * \tparam scalar_t An arithmetic type.
 * \tparam length   The number of values, must be greater than zero.
 *
 * \details
 *
 * The scalar backend is the reference implementation of seqan::simd::simd_backend. It works on every platform and
 * is meant for testing and as a template for new backends, not for speed. Its default width is 16 bytes, so
 * `seqan::simd::detail::default_simd_length<int16_t, scalar_backend>` is 8.
 *
 * ```cpp
 * using int16x8_t = seqan::simd::simd_type_t<int16_t, 8, seqan::simd::scalar_backend>;
 * ```
 */
template <typename scalar_t, size_t length>
struct scalar_backend
{
    static_assert(std::is_arithmetic_v<scalar_t>, "The scalar backend supports only arithmetic types.");
    static_assert(length > 0, "The length must be greater than zero.");

    //!\brief The vector type.
    using type = detail::scalar_vector<scalar_t, length>;
};

//!\brief seqan::simd::simd_traits for seqan::simd::detail::scalar_vector.
//!\ingroup utility_simd
template <typename scalar_t, size_t length_>
struct simd_traits<detail::scalar_vector<scalar_t, length_>>
{
    //!\brief The scalar type.
    using scalar_type = scalar_t;
    //!\brief The number of values.
    static constexpr size_t length = length_;
    //!\brief The size of the vector in bytes, as for the builtin backend.
    static constexpr size_t max_length = length == 1u ? length : sizeof(scalar_type) * length;
    //!\brief The type returned by the comparison operators.
    using mask_type = detail::scalar_vector<detail::scalar_mask_t<scalar_type>, length>;
    //!\brief A byte vector of the same size.
    using swizzle_type = detail::scalar_vector<uint8_t, max_length>;
    //!\brief The vector type with another scalar type of the same size.
    template <typename new_scalar_type>
        requires (sizeof(scalar_type) == sizeof(new_scalar_type))
    using rebind = detail::scalar_vector<new_scalar_type, length>;
};

} // namespace seqan::simd

namespace seqan::simd::detail
{

//!\brief The scalar backend defaults to 16-byte vectors.
template <>
inline constexpr auto default_simd_max_length<scalar_backend> = min_viable_uint_v<16u>;

} // namespace seqan::simd::detail
