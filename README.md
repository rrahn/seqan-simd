# seqan-simd

A header-only C++20 SIMD library in the namespace `seqan::simd`, extracted from
[SeqAn3](https://github.com/seqan/seqan3)'s `seqan3/utility/simd` module. It is designed so that SeqAn3 and other
libraries (e.g. [`pairwise_aligner`](https://github.com/rrahn/pairwise_aligner)) can depend on it, and so that
further SIMD backends can be plugged in without touching SeqAn3.

Part of the alignment GPU playground; see the umbrella spec
[rrahn/pairwise_aligner#32](https://github.com/rrahn/pairwise_aligner/issues/32).

## Requirements

* A C++20 compiler. Tested with GCC 12-15 and Clang 17-21 (with libc++), in C++20 and C++23, on x86_64 and arm64.
* CMake 3.25 or newer.

## Usage

Headers live under the include prefix `seqan/simd`, the CMake target is `seqan::simd`.

### Via CPM

```cmake
CPMAddPackage (NAME seqan-simd GITHUB_REPOSITORY rrahn/seqan-simd GIT_TAG main)
target_link_libraries (my_target PRIVATE seqan::simd)
```

### Via an installed package

```sh
cmake -B build -DSEQAN_SIMD_BUILD_TESTS=OFF -DCMAKE_INSTALL_PREFIX=/path/to/install
cmake --install build
```

```cmake
find_package (seqan-simd 0.1 REQUIRED CONFIG)
target_link_libraries (my_target PRIVATE seqan::simd)
```

## Backends

The vector type behind `seqan::simd::simd_type_t` comes from a pluggable backend. The default uses the GCC/Clang
vector extensions; `seqan::simd::scalar_backend` is a portable reference backend. See
[docs/backends.md](docs/backends.md) for what a backend must provide.

## Development

```sh
cmake -B build -DCMAKE_BUILD_TYPE=Release   # optionally -DCMAKE_CXX_STANDARD=23
cmake --build build
ctest --test-dir build --output-on-failure
```

Tests are built by default when seqan-simd is the top-level project (`SEQAN_SIMD_BUILD_TESTS`). GoogleTest is fetched
via CPM; set `CPM_SOURCE_CACHE` to share downloads between build directories.
[`test/header`](test/header) compiles every header on its own, twice, to check that it is self-contained, has an
include guard, has no cyclic includes, includes `platform.hpp` and defines nothing that breaks linking (taken over
from SeqAn3). [`test/consumer`](test/consumer) is an external project that checks consumption via CPM and via
`find_package`.

Code is formatted with clang-format 21 and cmake-format, using the configurations taken over from SeqAn3:

```sh
git ls-files '*.hpp' '*.cpp' | xargs clang-format --style=file -i
```

## Origin and license

The SIMD code is extracted from SeqAn3 (`include/seqan3/utility/simd`), which is licensed under the BSD 3-Clause
license, © 2006-2026 Knut Reinert & Freie Universität Berlin and © 2016-2026 Knut Reinert & MPI für molekulare
Genetik. Files taken over from SeqAn3 keep their original SPDX copyright headers. New code is © 2026 René Rahn.

seqan-simd is licensed under the BSD 3-Clause license, see [LICENSE](LICENSE).
