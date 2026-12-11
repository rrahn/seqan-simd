// SPDX-FileCopyrightText: 2026 René Rahn
// SPDX-License-Identifier: BSD-3-Clause

#include <cstdio>

#include <seqan/simd/platform.hpp>

int main()
{
    std::printf("seqan-simd %d.%d.%d\n", SEQAN_SIMD_VERSION_MAJOR, SEQAN_SIMD_VERSION_MINOR, SEQAN_SIMD_VERSION_PATCH);
    return SEQAN_SIMD_VERSION > 0 ? 0 : 1;
}
