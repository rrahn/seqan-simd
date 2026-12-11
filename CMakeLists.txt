# SPDX-FileCopyrightText: 2026 René Rahn
# SPDX-License-Identifier: BSD-3-Clause

cmake_minimum_required (VERSION 3.25)

# The version is defined once, in the platform header, and read from there.
file (STRINGS "${CMAKE_CURRENT_LIST_DIR}/include/seqan/simd/platform.hpp" seqan_simd_version_lines
      REGEX "^#define SEQAN_SIMD_VERSION_(MAJOR|MINOR|PATCH) ")
foreach (component MAJOR MINOR PATCH)
    string (REGEX REPLACE ".*#define SEQAN_SIMD_VERSION_${component} ([0-9]+).*" "\\1" seqan_simd_version_${component}
                          "${seqan_simd_version_lines}")
endforeach ()

project (seqan-simd
         VERSION "${seqan_simd_version_MAJOR}.${seqan_simd_version_MINOR}.${seqan_simd_version_PATCH}"
         DESCRIPTION "Header-only C++20 SIMD library extracted from SeqAn3"
         HOMEPAGE_URL "https://github.com/rrahn/seqan-simd"
         LANGUAGES CXX)

option (SEQAN_SIMD_INSTALL "Generate the install target of seqan-simd." ${PROJECT_IS_TOP_LEVEL})
option (SEQAN_SIMD_BUILD_TESTS "Build the tests of seqan-simd." ${PROJECT_IS_TOP_LEVEL})

include (GNUInstallDirs)

add_library (seqan_simd INTERFACE)
add_library (seqan::simd ALIAS seqan_simd)
set_target_properties (seqan_simd PROPERTIES EXPORT_NAME simd)
target_include_directories (seqan_simd INTERFACE "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>"
                                                 "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>")
target_compile_features (seqan_simd INTERFACE cxx_std_20)

if (SEQAN_SIMD_INSTALL)
    include (CMakePackageConfigHelpers)

    set (seqan_simd_config_install_dir "${CMAKE_INSTALL_DATADIR}/cmake/seqan-simd")

    install (DIRECTORY "${PROJECT_SOURCE_DIR}/include/" DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}")
    install (TARGETS seqan_simd EXPORT seqan_simd_targets)
    install (EXPORT seqan_simd_targets
             NAMESPACE seqan::
             FILE seqan-simd-targets.cmake
             DESTINATION "${seqan_simd_config_install_dir}")

    configure_package_config_file (
        "${PROJECT_SOURCE_DIR}/cmake/seqan-simd-config.cmake.in" "${PROJECT_BINARY_DIR}/seqan-simd-config.cmake"
        INSTALL_DESTINATION "${seqan_simd_config_install_dir}")
    write_basic_package_version_file ("${PROJECT_BINARY_DIR}/seqan-simd-config-version.cmake"
                                      COMPATIBILITY SameMinorVersion ARCH_INDEPENDENT)
    install (FILES "${PROJECT_BINARY_DIR}/seqan-simd-config.cmake"
                   "${PROJECT_BINARY_DIR}/seqan-simd-config-version.cmake"
             DESTINATION "${seqan_simd_config_install_dir}")
    install (FILES "${PROJECT_SOURCE_DIR}/LICENSE" DESTINATION "${CMAKE_INSTALL_DATADIR}/doc/seqan-simd")
endif ()

if (SEQAN_SIMD_BUILD_TESTS)
    enable_testing ()
    add_subdirectory (test)
endif ()
