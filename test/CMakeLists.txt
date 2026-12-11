# SPDX-FileCopyrightText: 2026 René Rahn
# SPDX-License-Identifier: BSD-3-Clause

include ("${PROJECT_SOURCE_DIR}/cmake/CPM.cmake")
include ("${PROJECT_SOURCE_DIR}/cmake/package-lock.cmake")

CPMGetPackage (googletest)

include (GoogleTest)

# Adds a GoogleTest executable and registers each of its test cases with CTest. TEST_SUFFIX is appended to the CTest
# names, which is needed if the same sources are built more than once.
#   seqan_simd_add_test (<name> SOURCES <source>... [COMPILE_OPTIONS <option>...] [TEST_SUFFIX <suffix>])
function (seqan_simd_add_test name)
    cmake_parse_arguments (PARSE_ARGV 1 arg "" "TEST_SUFFIX" "SOURCES;COMPILE_OPTIONS")

    add_executable (${name} ${arg_SOURCES})
    target_link_libraries (${name} PRIVATE seqan::simd seqan_simd_test GTest::gtest_main)
    target_compile_options (${name} PRIVATE ${arg_COMPILE_OPTIONS})
    gtest_discover_tests (${name} DISCOVERY_MODE PRE_TEST TEST_SUFFIX "${arg_TEST_SUFFIX}")
endfunction ()

if (CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64|i.86)$")
    set (SEQAN_SIMD_TEST_X86 TRUE)
    # Built without instruction set flags; skips a test binary if the CPU lacks its instruction set.
    add_executable (seqan_simd_isa_launcher isa_launcher.cpp)
endif ()

# Like seqan_simd_add_test, and on x86 additionally builds the test for SSE4.2, AVX2 and AVX-512. These variants are
# registered as one CTest test each (<name>.<isa>) and are skipped at runtime if the CPU lacks the instruction set.
#   seqan_simd_add_isa_test (<name> SOURCES <source>...)
function (seqan_simd_add_isa_test name)
    cmake_parse_arguments (PARSE_ARGV 1 arg "" "" "SOURCES")

    seqan_simd_add_test (${name} SOURCES ${arg_SOURCES})

    if (NOT SEQAN_SIMD_TEST_X86)
        return ()
    endif ()

    set (sse4_flags -msse4.2)
    set (avx2_flags -mavx2)
    set (avx512_flags -mavx512f -mavx512bw -mavx512dq)
    foreach (isa IN ITEMS sse4 avx2 avx512)
        add_executable (${name}_${isa} ${arg_SOURCES})
        target_link_libraries (${name}_${isa} PRIVATE seqan::simd seqan_simd_test GTest::gtest_main)
        target_compile_options (${name}_${isa} PRIVATE ${${isa}_flags})
        add_test (NAME ${name}.${isa} COMMAND seqan_simd_isa_launcher ${isa} $<TARGET_FILE:${name}_${isa}>)
        set_tests_properties (${name}.${isa} PROPERTIES SKIP_RETURN_CODE 77)
    endforeach ()
endfunction ()

# Shared settings of all tests.
add_library (seqan_simd_test INTERFACE)
target_include_directories (seqan_simd_test INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_options (seqan_simd_test INTERFACE -Wall -Wextra -Werror -pedantic)

add_subdirectory (unit)
add_subdirectory (header)
