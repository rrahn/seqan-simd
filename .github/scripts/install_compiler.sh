#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 René Rahn
# SPDX-License-Identifier: BSD-3-Clause

# Installs a compiler on a GitHub-hosted Ubuntu 24.04 runner (x86_64 or arm64) and exports CC, CXX and CXXFLAGS
# to $GITHUB_ENV. Usage: install_compiler.sh gcc-<version>|clang-<version>
# Clang uses libc++, as in SeqAn3's CI.

set -Eeuxo pipefail

compiler="${1:?usage: install_compiler.sh gcc-<version>|clang-<version>}"
version="${compiler#*-}"

sudo apt-get update

case "${compiler}" in
    gcc-*)
        # apt treats unknown names containing '+' as regex, so match the exact package name.
        if ! apt-cache show "g++-${version}" 2> /dev/null | grep -qx "Package: g++-${version}"; then
            sudo add-apt-repository -y ppa:ubuntu-toolchain-r/test
            sudo apt-get update
        fi
        sudo apt-get install -y --no-install-recommends "g++-${version}"
        {
            echo "CC=gcc-${version}"
            echo "CXX=g++-${version}"
        } >> "${GITHUB_ENV}"
        ;;
    clang-*)
        # Add the apt.llvm.org repository directly; llvm.sh probes the server and fails on transient network errors.
        codename="$(lsb_release -cs)"
        wget -qO- --tries=5 https://apt.llvm.org/llvm-snapshot.gpg.key | sudo tee /etc/apt/trusted.gpg.d/apt.llvm.org.asc
        echo "deb https://apt.llvm.org/${codename}/ llvm-toolchain-${codename}-${version} main" |
            sudo tee "/etc/apt/sources.list.d/llvm-${version}.list"
        sudo apt-get update
        sudo apt-get install -y --no-install-recommends "clang-${version}" "libc++-${version}-dev" \
            "libc++abi-${version}-dev" "libunwind-${version}-dev"
        {
            echo "CC=clang-${version}"
            echo "CXX=clang++-${version}"
            echo "CXXFLAGS=-stdlib=libc++"
        } >> "${GITHUB_ENV}"
        ;;
    *)
        echo "Unknown compiler '${compiler}'." >&2
        exit 1
        ;;
esac
