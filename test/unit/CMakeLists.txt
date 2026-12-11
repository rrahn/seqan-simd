# SPDX-FileCopyrightText: 2026 René Rahn
# SPDX-License-Identifier: BSD-3-Clause

seqan_simd_add_test (platform_test SOURCES platform_test.cpp)
seqan_simd_add_test (aligned_allocator_test SOURCES aligned_allocator_test.cpp)

seqan_simd_add_isa_test (simd_test SOURCES simd_test.cpp)
seqan_simd_add_isa_test (simd_algorithm_test SOURCES simd_algorithm_test.cpp)
seqan_simd_add_isa_test (builtin_simd_test SOURCES detail/builtin_simd_test.cpp)
seqan_simd_add_isa_test (default_simd_backend_test SOURCES detail/default_simd_backend_test.cpp)
seqan_simd_add_isa_test (default_simd_length_builtin_simd_test SOURCES detail/default_simd_length_builtin_simd_test.cpp)

# The backend-agnostic tests run against the scalar reference backend as well.
seqan_simd_add_test (scalar_backend_test SOURCES scalar_backend_test.cpp)
foreach (test IN ITEMS simd_test simd_algorithm_test)
    seqan_simd_add_test (
        ${test}_scalar_backend
        SOURCES ${test}.cpp
        COMPILE_OPTIONS -DSEQAN_SIMD_TEST_BACKEND=seqan::simd::scalar_backend
        TEST_SUFFIX .scalar_backend)
endforeach ()
