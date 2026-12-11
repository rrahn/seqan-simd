// SPDX-FileCopyrightText: 2006-2026 Knut Reinert & Freie Universität Berlin
// SPDX-FileCopyrightText: 2016-2026 Knut Reinert & MPI für molekulare Genetik
// SPDX-License-Identifier: BSD-3-Clause

/*!\file
 * \brief Provides seqan::simd::detail::default_simd_backend
 * \author Marcel Ehrhardt <marcel.ehrhardt AT fu-berlin.de>
 */

#pragma once

#include <seqan/simd/detail/builtin_simd.hpp>

namespace seqan::simd::detail
{

/*!\brief seqan::simd::detail::default_simd_backend is the default used implementation of
 * seqan::simd::simd_type.
 * \ingroup utility_simd
 * \tparam scalar_t The underlying type of a simd vector
 * \tparam length The number of packed values in a simd vector
 */
template <typename scalar_t, size_t length>
using default_simd_backend = builtin_simd<scalar_t, length>;
} // namespace seqan::simd::detail
