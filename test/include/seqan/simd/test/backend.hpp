// SPDX-FileCopyrightText: 2026 René Rahn
// SPDX-License-Identifier: BSD-3-Clause

/*!\file
 * \brief Provides the simd types of the backend under test.
 *
 * Backend-agnostic tests use seqan::simd::test::simd_type(_t) instead of seqan::simd::simd_type(_t). Without
 * SEQAN_SIMD_TEST_BACKEND they are the same types; compiling with
 * -DSEQAN_SIMD_TEST_BACKEND=seqan::simd::scalar_backend runs the same tests against the scalar backend.
 */

#pragma once

#include <seqan/simd/scalar_backend.hpp>
#include <seqan/simd/simd.hpp>

#ifndef SEQAN_SIMD_TEST_BACKEND
#    define SEQAN_SIMD_TEST_BACKEND ::seqan::simd::detail::default_simd_backend
#endif

namespace seqan::simd::test
{

//!\brief seqan::simd::simd_type with the backend under test.
template <typename scalar_t, size_t length = detail::default_simd_length<scalar_t, SEQAN_SIMD_TEST_BACKEND>>
using simd_type = simd::simd_type<scalar_t, length, SEQAN_SIMD_TEST_BACKEND>;

//!\brief seqan::simd::simd_type_t with the backend under test.
template <typename scalar_t, size_t length = detail::default_simd_length<scalar_t, SEQAN_SIMD_TEST_BACKEND>>
using simd_type_t = typename simd_type<scalar_t, length>::type;

} // namespace seqan::simd::test
