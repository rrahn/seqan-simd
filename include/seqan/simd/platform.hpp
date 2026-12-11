// SPDX-FileCopyrightText: 2026 René Rahn
// SPDX-License-Identifier: BSD-3-Clause

/*!\file
 * \brief Provides platform checks and the version macros of seqan-simd.
 */

#pragma once

// ============================================================================
//  C++ standard
// ============================================================================

#if defined(_MSVC_LANG)
#    define SEQAN_SIMD_CPLUSPLUS _MSVC_LANG
#else
#    define SEQAN_SIMD_CPLUSPLUS __cplusplus
#endif

#if SEQAN_SIMD_CPLUSPLUS < 202002L
#    error "seqan-simd requires C++20 or newer, make sure that the C++20 mode is enabled (e.g. -std=c++20)."
#endif

// ============================================================================
//  Version
// ============================================================================

//!\brief The major version of seqan-simd.
#define SEQAN_SIMD_VERSION_MAJOR 0
//!\brief The minor version of seqan-simd.
#define SEQAN_SIMD_VERSION_MINOR 1
//!\brief The patch version of seqan-simd.
#define SEQAN_SIMD_VERSION_PATCH 0

//!\brief The full version of seqan-simd as a single integer, e.g. 1.2.3 becomes 10203.
#define SEQAN_SIMD_VERSION                                                                                             \
    (SEQAN_SIMD_VERSION_MAJOR * 10000 + SEQAN_SIMD_VERSION_MINOR * 100 + SEQAN_SIMD_VERSION_PATCH)

// ============================================================================
//  Documentation
// ============================================================================

//!\brief Expands to its argument only when generating documentation, otherwise to nothing.
#ifndef SEQAN_SIMD_DOXYGEN_ONLY
#    define SEQAN_SIMD_DOXYGEN_ONLY(x)
#endif
