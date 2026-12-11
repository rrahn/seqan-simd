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

#if defined(__clang__)
/*!\brief Forwards the default length of seqan::simd::detail::builtin_simd to the alias.
 * \ingroup utility_simd
 *
 * \details
 *
 * GCC treats the alias as the same template as seqan::simd::detail::builtin_simd (CWG 1286), so the specialisation
 * for builtin_simd is used and this one would be a redefinition. Clang treats the alias as a distinct template
 * argument and would otherwise fall back to the primary template, i.e. a default length of 1.
 */
template <>
inline constexpr auto default_simd_max_length<default_simd_backend> = default_simd_max_length<builtin_simd>;
#endif
} // namespace seqan::simd::detail
