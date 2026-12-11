// SPDX-FileCopyrightText: 2026 René Rahn
// SPDX-License-Identifier: BSD-3-Clause

// Runs a test executable only if the CPU supports the instruction set it was compiled for.
// usage: isa_launcher <sse4|avx2|avx512> <executable> [arguments...]
// Returns 77 (registered as SKIP_RETURN_CODE) if the instruction set is not supported.
// This file is compiled without instruction set flags so that the check itself runs on every CPU.

#include <cstdio>
#include <cstring>
#include <unistd.h>

namespace
{

constexpr int skip_return_code = 77;

bool cpu_supports(char const * isa)
{
#if defined(__x86_64__) || defined(__i386__)
    __builtin_cpu_init();
    if (std::strcmp(isa, "sse4") == 0)
        return __builtin_cpu_supports("sse4.2");
    if (std::strcmp(isa, "avx2") == 0)
        return __builtin_cpu_supports("avx2");
    if (std::strcmp(isa, "avx512") == 0)
        return __builtin_cpu_supports("avx512f") && __builtin_cpu_supports("avx512bw")
            && __builtin_cpu_supports("avx512dq");
#else
    (void)isa;
#endif
    return false;
}

} // namespace

int main(int argc, char ** argv)
{
    if (argc < 3)
    {
        std::fprintf(stderr, "usage: %s <sse4|avx2|avx512> <executable> [arguments...]\n", argv[0]);
        return 1;
    }

    if (std::strcmp(argv[1], "sse4") != 0 && std::strcmp(argv[1], "avx2") != 0 && std::strcmp(argv[1], "avx512") != 0)
    {
        std::fprintf(stderr, "Unknown instruction set '%s'.\n", argv[1]);
        return 1;
    }

    if (!cpu_supports(argv[1]))
    {
        std::printf("Skipped: this CPU does not support %s.\n", argv[1]);
        return skip_return_code;
    }

    execv(argv[2], argv + 2);
    std::perror("execv");
    return 1;
}
