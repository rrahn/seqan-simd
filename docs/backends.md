# SIMD backends

`seqan::simd::simd_type<scalar_t, length, backend>` selects the vector type for a scalar type and length. The backend is
a class template; its nested `type` is the vector type that the rest of the library works on.

| Backend | Header | Use |
|---|---|---|
| `seqan::simd::detail::builtin_simd` (default) | `<seqan/simd/detail/builtin_simd.hpp>` | GCC/Clang vector extensions with SSE4, AVX2 and AVX-512 fast paths |
| `seqan::simd::scalar_backend` | `<seqan/simd/scalar_backend.hpp>` | Portable reference implementation, an array plus loops |

```cpp
#include <seqan/simd/scalar_backend.hpp>
#include <seqan/simd/simd.hpp>

using default_t = seqan::simd::simd_type_t<int16_t>;                                 // builtin_simd
using scalar_t = seqan::simd::simd_type_t<int16_t, 8, seqan::simd::scalar_backend>; // scalar_backend
```

The length comes before the backend, so an explicit backend needs an explicit length. The default length for a backend
is `seqan::simd::detail::default_simd_length<scalar_t, backend>`.

## What a backend must provide

The requirements are checked by the concept `seqan::simd::simd_backend<backend, scalar_t, length>`, which constrains
`simd_type`. For `vector_t = backend<scalar_t, length>::type`:

1. `backend` is a `template <typename scalar_t, size_t length>` class template with a nested `type`.
2. `seqan::simd::simd_traits<vector_t>` is specialised with:
   * `scalar_type` equal to `scalar_t` and `length` equal to `length`;
   * `max_length`, the vector size in bytes;
   * `mask_type`, the result type of the comparison operators (all bits set for true, zero for false);
   * `swizzle_type`, a byte vector of `max_length` elements;
   * `rebind<other_t>`, the vector type for another scalar type of the same size.
3. `vector_t` models `seqan::simd::simd_concept`: the arithmetic operators `+ - * /`, the comparison operators returning
   `mask_type`, and `operator[]`.
4. `vector_t` is `std::semiregular`, value-initialisation yields zeros, it is brace-initialisable from up to `length`
   scalars (missing values are zero), `operator[]` returns an assignable reference, and indexing a const vector
   yields a value convertible to `scalar_t`. The concept checks brace initialisation from exactly `length` scalars.

The generic implementations in `<seqan/simd/algorithm.hpp>` (`fill`, `iota`, `load`, `store`, `transpose`,
`upcast`, `extract_*`) use only these operations, so every backend gets them. The ISA-specific fast paths are only
taken for `builtin_simd` vectors.

Optionally, specialise `seqan::simd::detail::default_simd_max_length<backend>` with the natural vector size in bytes.
It determines `default_simd_length`; without it the default length is 1.

`<seqan/simd/scalar_backend.hpp>` is the smallest complete example and the template for new backends.

## Testing a backend

`test/include/seqan/simd/test/backend.hpp` defines `seqan::simd::test::simd_type(_t)`, which uses the backend named by
the macro `SEQAN_SIMD_TEST_BACKEND` (default: `builtin_simd`). `simd_test` and `simd_algorithm_test` use it and are
built a second time with `-DSEQAN_SIMD_TEST_BACKEND=seqan::simd::scalar_backend`; their CTest names get the suffix
`.scalar_backend`. A new backend is tested by adding the same registration in `test/unit/CMakeLists.txt`.

## Possible further backends

* `std::experimental::simd` / `std::simd` (C++26): `type` wraps `fixed_size_simd<scalar_t, length>`, which lacks
  brace initialisation and a mutable `operator[]`, so a thin wrapper is needed.
* Google Highway: tag-based API with runtime dispatch; a wrapper type holding a `Vec` per target.
* Arm NEON: GCC/Clang vector extensions already map to NEON, so `builtin_simd` works on arm64 today without fast paths.
* Arm SVE: scalable vector types are sizeless and cannot be class members, which conflicts with the fixed `length`
  required here; only fixed-width SVE (`-msve-vector-bits`) fits this design.
