# SPDX-FileCopyrightText: 2026 René Rahn
# SPDX-License-Identifier: BSD-3-Clause

# An external project that consumes seqan-simd, either
#   * via CPM (-DSEQAN_SIMD_CONSUMER_MODE=CPM), pointing CPM at a local checkout of seqan-simd, or
#   * via an installed package (-DSEQAN_SIMD_CONSUMER_MODE=FIND_PACKAGE, with CMAKE_PREFIX_PATH set to the install).

cmake_minimum_required (VERSION 3.25)
project (seqan_simd_consumer LANGUAGES CXX)

set (SEQAN_SIMD_CONSUMER_MODE
     "CPM"
     CACHE STRING "How to obtain seqan-simd: CPM or FIND_PACKAGE.")
set_property (CACHE SEQAN_SIMD_CONSUMER_MODE PROPERTY STRINGS CPM FIND_PACKAGE)
set (SEQAN_SIMD_SOURCE_DIR
     "${CMAKE_CURRENT_LIST_DIR}/../.."
     CACHE PATH "The seqan-simd checkout, providing CPM, the package lock and, in CPM mode, seqan-simd itself.")

include ("${SEQAN_SIMD_SOURCE_DIR}/cmake/CPM.cmake")
include ("${SEQAN_SIMD_SOURCE_DIR}/cmake/package-lock.cmake")

if (SEQAN_SIMD_CONSUMER_MODE STREQUAL "CPM")
    CPMAddPackage (NAME seqan-simd SOURCE_DIR "${SEQAN_SIMD_SOURCE_DIR}")

    if (TARGET seqan_simd_test)
        message (FATAL_ERROR "The tests of seqan-simd must not be built when it is consumed as a subproject.")
    endif ()
elseif (SEQAN_SIMD_CONSUMER_MODE STREQUAL "FIND_PACKAGE")
    find_package (seqan-simd 0.1 REQUIRED CONFIG)
else ()
    message (FATAL_ERROR "Unknown SEQAN_SIMD_CONSUMER_MODE '${SEQAN_SIMD_CONSUMER_MODE}'.")
endif ()

CPMGetPackage (googletest)

include (GoogleTest)
enable_testing ()

add_executable (consumer_test consumer_test.cpp)
target_link_libraries (consumer_test PRIVATE seqan::simd GTest::gtest_main)
gtest_discover_tests (consumer_test DISCOVERY_MODE PRE_TEST)
