// SPDX-FileCopyrightText: 2006-2026 Knut Reinert & Freie Universität Berlin
// SPDX-FileCopyrightText: 2016-2026 Knut Reinert & MPI für molekulare Genetik
// SPDX-License-Identifier: BSD-3-Clause

/*!\file
 * \brief Provides seqan::simd::simd_traits
 * \author Marcel Ehrhardt <marcel.ehrhardt AT fu-berlin.de>
 */

#pragma once

#include <seqan/simd/platform.hpp>

namespace seqan::simd
{

/*!\brief seqan::simd::simd_traits is the trait class that provides uniform interface
 *        to the properties of simd_t types.
 * \ingroup utility_simd
 * \tparam simd_t The simd type that satisfies seqan::simd::simd_concept.
 *
 * The class defines the following member variables and types:
 * * scalar_type - the underlying type of a simd vector
 * * length - the number of packed values in a simd vector
 * * max_length - the maximum number of packable values in a simd vector, if the underlying type would be [u]int8_t
 * * mask_type - the type returned by comparison operators
 * * swizzle_type - the type used to define how to swizzle a simd vector
 * * rebind - the type used to rebind a simd vector to another scalar_type
 *
 * \include test/snippet/utility/simd/simd_traits.cpp
 */
template <typename simd_t>
struct simd_traits
#if SEQAN_SIMD_DOXYGEN_ONLY(1) 0
{
    /*!\brief The underlying type of a simd vector (is not defined if *simd_t*
     * does not model *seqan::simd::simd*)
     */
    using scalar_type = IMPLEMENTATION_DEFINED;
    /*!\brief The number of packed values in a simd vector (is not defined if
     * *simd_t* does not model *seqan::simd::simd*)
     */
    static constexpr auto length = IMPLEMENTATION_DEFINED;
    /*!\brief The maximum number of packable values in a simd vector, if the
     * underlying type would be *[u]int8_t* (is not defined if *simd_t* does not
     * model *seqan::simd::simd*)
     */
    static constexpr auto max_length = IMPLEMENTATION_DEFINED;
    /*!\brief The type returned by comparison operators (is not defined if
     * *simd_t* does not model *seqan::simd::simd*)
     */
    using mask_type = IMPLEMENTATION_DEFINED;
    /*!\brief The type used to define how to swizzle a simd vector (is not
     * defined if *simd_t* does not model *seqan::simd::simd*)
     */
    using swizzle_type = IMPLEMENTATION_DEFINED;
    /*!\brief The type used to rebind a simd vector to another scalar_type (is not defined if *simd_t* does not model
     * seqan::simd::simd*)
     */
    using rebind = IMPLEMENTATION_DEFINED;
}
#endif
;

} // namespace seqan::simd
