# SPDX-FileCopyrightText: 2006-2026 Knut Reinert & Freie Universität Berlin
# SPDX-FileCopyrightText: 2016-2026 Knut Reinert & MPI für molekulare Genetik
# SPDX-License-Identifier: BSD-3-Clause

# Generates the source file of one header sub-test, see test/header/CMakeLists.txt.
# Taken over from SeqAn3 (test/header/generate_header_source.cmake) and adapted to seqan-simd.
#
# cmake -DHEADER_FILE_ABSOLUTE=<path> -DHEADER_FILE_INCLUDE=<include> -DHEADER_TARGET_SOURCE=<output>
#       -DHEADER_SUB_TEST=header-guard|no-self-include -DHEADER_TEST_SUITE=<id> -DHEADER_TEST_NAME=<id>
#       -DHEADER_PLATFORM_CHECK=ON|OFF -P generate_header_source.cmake

cmake_minimum_required (VERSION 3.25)

file (WRITE "${HEADER_TARGET_SOURCE}" "")

# cmake-format: off

if (HEADER_SUB_TEST STREQUAL "no-self-include")
    # Pastes the header without its include guard: if any header it includes includes it again, the declarations clash.
    file (READ "${HEADER_FILE_ABSOLUTE}" header_content)
    string (REPLACE "#pragma once" "" header_content "${header_content}")

    file (APPEND "${HEADER_TARGET_SOURCE}"
          "// seqan-simd-header-test-no-self-include-start\n"
          "${header_content}\n"
          "// seqan-simd-header-test-no-self-include-end\n\n")
else ()
    # Includes the header twice: without an include guard, the second include produces redeclaration errors.
    file (APPEND "${HEADER_TARGET_SOURCE}"
          "// seqan-simd-header-test-header-guard-start\n"
          "#include <${HEADER_FILE_INCLUDE}>\n"
          "#include <${HEADER_FILE_INCLUDE}>\n"
          "// seqan-simd-header-test-header-guard-end\n\n")
endif ()

# Follows the header, so the header cannot rely on GoogleTest pulling in standard headers for it.
file (APPEND "${HEADER_TARGET_SOURCE}"
      "// seqan-simd-header-test-dependencies-start\n"
      "#include <gtest/gtest.h>\n"
      "TEST(${HEADER_TEST_SUITE}, ${HEADER_TEST_NAME}) {}\n"
      "// seqan-simd-header-test-dependencies-end\n\n")

if (HEADER_PLATFORM_CHECK)
    file (APPEND "${HEADER_TARGET_SOURCE}"
          "// seqan-simd-header-test-platform-start\n"
          "#ifndef SEQAN_SIMD_VERSION\n"
          "#    error \"The header '${HEADER_FILE_INCLUDE}' is missing #include <seqan/simd/platform.hpp>.\"\n"
          "#endif\n"
          "// seqan-simd-header-test-platform-end\n")
endif ()

# cmake-format: on
