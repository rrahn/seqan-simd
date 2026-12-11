# SPDX-FileCopyrightText: 2026 René Rahn
# SPDX-License-Identifier: BSD-3-Clause

# CPM Package Lock, following the conventions of SeqAn3's cmake/package-lock.cmake.
# Each package has a (project-prefixed) version cache variable, so that the version can be changed without changing
# this file, e.g. when packaging against a system-provided googletest.

# cmake-format: off

# googletest
set (SEQAN_SIMD_GOOGLETEST_VERSION 1.18.0 CACHE STRING "")
CPMDeclarePackage (googletest
                   NAME GTest
                   VERSION ${SEQAN_SIMD_GOOGLETEST_VERSION}
                   GITHUB_REPOSITORY google/googletest
                   SYSTEM TRUE
                   OPTIONS "BUILD_GMOCK OFF" "INSTALL_GTEST OFF" "CMAKE_MESSAGE_LOG_LEVEL WARNING")

# cmake-format: on
