# SPDX-FileCopyrightText: 2006-2026 Knut Reinert & Freie Universität Berlin
# SPDX-FileCopyrightText: 2016-2026 Knut Reinert & MPI für molekulare Genetik
# SPDX-License-Identifier: BSD-3-Clause

# Header test, taken over from SeqAn3 (test/header) and adapted to seqan-simd.
#
# Every header is compiled twice, each time in its own translation unit and without any other header in front of it:
#
# * <header>-header-guard.cpp includes the header twice. A missing include guard produces redeclaration errors.
# * <header>-no-self-include.cpp contains the header itself without `#pragma once`. If any header it includes includes
#   it again (cyclic include), the declarations clash.
#
# Both translation units check that the header is self-contained. With PLATFORM_CHECK, they also check that the header
# includes <seqan/simd/platform.hpp>. All object files are linked into one executable, so a header that defines a
# non-inline variable or function (e.g. a global or a static class member) fails with a multiple-definition error.
#
#   seqan_simd_header_test (<name> BASE_DIR <dir> [PLATFORM_CHECK] [BUILD_ONLY] [COMPILE_OPTIONS <option>...])
#
# Tests all headers below BASE_DIR in the executable <name>_header_test. BUILD_ONLY does not register it with CTest,
# e.g. because the build machine might not support the instruction set it is compiled for.
function (seqan_simd_header_test name)
    cmake_parse_arguments (PARSE_ARGV 1 arg "PLATFORM_CHECK;BUILD_ONLY" "BASE_DIR" "COMPILE_OPTIONS")

    file (GLOB_RECURSE header_files
          RELATIVE "${arg_BASE_DIR}"
          CONFIGURE_DEPENDS "${arg_BASE_DIR}/*.hpp")
    if (NOT header_files)
        return ()
    endif ()

    set (target "${name}_header_test")
    add_executable (${target})
    target_link_libraries (${target} PRIVATE GTest::gtest_main)

    foreach (header IN LISTS header_files)
        string (MAKE_C_IDENTIFIER "${header}" header_id)

        foreach (sub_test IN ITEMS header-guard no-self-include)
            string (MAKE_C_IDENTIFIER "${sub_test}" sub_test_id)
            set (source "${CMAKE_CURRENT_BINARY_DIR}/${target}_files/${header}-${sub_test}.cpp")
            set (object "${target}-${header_id}-${sub_test}")

            add_custom_command (OUTPUT "${source}"
                                COMMAND "${CMAKE_COMMAND}" #
                                        "-DHEADER_FILE_ABSOLUTE=${arg_BASE_DIR}/${header}"
                                        "-DHEADER_FILE_INCLUDE=${header}" #
                                        "-DHEADER_TARGET_SOURCE=${source}" #
                                        "-DHEADER_SUB_TEST=${sub_test}" #
                                        "-DHEADER_TEST_SUITE=${target}" #
                                        "-DHEADER_TEST_NAME=${header_id}_${sub_test_id}"
                                        "-DHEADER_PLATFORM_CHECK=${arg_PLATFORM_CHECK}" #
                                        -P "${CMAKE_CURRENT_SOURCE_DIR}/generate_header_source.cmake"
                                DEPENDS "${arg_BASE_DIR}/${header}"
                                        "${CMAKE_CURRENT_SOURCE_DIR}/generate_header_source.cmake")

            add_library (${object} OBJECT "${source}")
            target_link_libraries (${object} PRIVATE seqan::simd seqan_simd_test seqan_simd_header_test_options
                                                     GTest::gtest)
            target_compile_options (${object} PRIVATE ${arg_COMPILE_OPTIONS})
            target_sources (${target} PRIVATE $<TARGET_OBJECTS:${object}>)
        endforeach ()
    endforeach ()

    if (NOT arg_BUILD_ONLY)
        add_test (NAME header/${target} COMMAND ${target})
    endif ()
endfunction ()

add_library (seqan_simd_header_test_options INTERFACE)
# The no-self-include sources contain the header itself, so its namespace-scope constants become unused locals.
target_compile_options (seqan_simd_header_test_options INTERFACE -Wno-unused-const-variable -Wno-unused-variable)

seqan_simd_header_test (
    seqan_simd
    BASE_DIR "${PROJECT_SOURCE_DIR}/include"
    PLATFORM_CHECK)
seqan_simd_header_test (seqan_simd_test BASE_DIR "${PROJECT_SOURCE_DIR}/test/include")

# The instruction set specific code is only compiled if the instruction set is enabled. These executables are only
# built, because the build machine might not support the instruction set.
if (CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64|i.86)$")
    seqan_simd_header_test (
        seqan_simd_sse4
        BASE_DIR "${PROJECT_SOURCE_DIR}/include"
        PLATFORM_CHECK BUILD_ONLY
        COMPILE_OPTIONS -msse4.2)
    seqan_simd_header_test (
        seqan_simd_avx2
        BASE_DIR "${PROJECT_SOURCE_DIR}/include"
        PLATFORM_CHECK BUILD_ONLY
        COMPILE_OPTIONS -mavx2)
    seqan_simd_header_test (
        seqan_simd_avx512
        BASE_DIR "${PROJECT_SOURCE_DIR}/include"
        PLATFORM_CHECK BUILD_ONLY
        COMPILE_OPTIONS -mavx512f -mavx512bw -mavx512dq)
endif ()
