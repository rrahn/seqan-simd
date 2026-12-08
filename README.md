# seqan-simd

A header-only C++20 SIMD library in the namespace `seqan::simd`, extracted from `seqan3/utility/simd`. It is designed so that SeqAn3 and other libraries (e.g. `pairwise_aligner`) can depend on it, and so that further SIMD backends can be plugged in without touching SeqAn3.

Part of the alignment GPU playground; see the umbrella spec in [rrahn/pairwise_aligner](https://github.com/rrahn/pairwise_aligner/issues).

## License

BSD 3-Clause, see [LICENSE](LICENSE).
