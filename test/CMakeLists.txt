# SPDX-FileCopyrightText: 2026 René Rahn
# SPDX-License-Identifier: BSD-3-Clause

include ("${PROJECT_SOURCE_DIR}/cmake/CPM.cmake")
include ("${PROJECT_SOURCE_DIR}/cmake/package-lock.cmake")

CPMGetPackage (googletest)

include (GoogleTest)

# Adds a GoogleTest executable and registers each of its test cases with CTest.
#   seqan_simd_add_test (<name> SOURCES <source>... [COMPILE_OPTIONS <option>...])
function (seqan_simd_add_test name)
    cmake_parse_arguments (PARSE_ARGV 1 arg "" "" "SOURCES;COMPILE_OPTIONS")

    add_executable (${name} ${arg_SOURCES})
    target_link_libraries (${name} PRIVATE seqan::simd seqan_simd_test GTest::gtest_main)
    target_compile_options (${name} PRIVATE ${arg_COMPILE_OPTIONS})
    gtest_discover_tests (${name} DISCOVERY_MODE PRE_TEST)
endfunction ()

# Shared settings of all tests.
add_library (seqan_simd_test INTERFACE)
target_include_directories (seqan_simd_test INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_options (seqan_simd_test INTERFACE -Wall -Wextra -Werror -pedantic)

add_subdirectory (unit)
add_subdirectory (header)
