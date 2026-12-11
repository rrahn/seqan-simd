// SPDX-FileCopyrightText: 2006-2026 Knut Reinert & Freie Universität Berlin
// SPDX-FileCopyrightText: 2016-2026 Knut Reinert & MPI für molekulare Genetik
// SPDX-License-Identifier: BSD-3-Clause

/*!\file
 * \brief Provides seqan::simd::simd_concept.
 * \author Marcel Ehrhardt <marcel.ehrhardt AT fu-berlin.de>
 */

#pragma once

#include <concepts>
#include <cstddef>
#include <type_traits>
#include <utility>

#include <seqan/simd/simd_traits.hpp>

namespace seqan::simd::detail
{
//!\cond
template <template <typename> typename rebind>
struct simd_traits_has_rebind : std::true_type
{};
// NOTE: this definition should be used for seqan::simd, but gcc has a bug that it will not fail silently if
// simd_t is a pointer to a incomplete type. Furthermore the is_pointer_v should prevent those cases by checking the type
// beforehand, but for some reasons the short-circuit semantic of `&&` does not work in this case and gcc still evaluates
// the requires clause which in turn triggers the error.
//
// If this concept is used directly on incomplete types it will produces this compiler error:
//     error: invalid use of incomplete type ‘struct incomplete::template_type<int>’
//          requires std::same_as<decltype(a - b), simd_t>;
template <typename simd_t>
concept simd_concept = requires (simd_t a, simd_t b) {
    typename simd_traits<std::remove_reference_t<simd_t>>::scalar_type;
    typename simd_traits<std::remove_reference_t<simd_t>>::mask_type;
    typename simd_traits<std::remove_reference_t<simd_t>>::swizzle_type;
    requires simd_traits_has_rebind<simd_traits<std::remove_reference_t<simd_t>>::template rebind>::value;

    // require that static member variables are defined
    requires std::integral<decltype(simd_traits<std::remove_reference_t<simd_t>>::length)>;
    requires std::integral<decltype(simd_traits<std::remove_reference_t<simd_t>>::max_length)>;

    // assume array access that returns a scalar_type type
    { a[0] } -> std::convertible_to<typename simd_traits<std::remove_reference_t<simd_t>>::scalar_type>;

    // require comparison operators
    { a == b } -> std::same_as<typename simd_traits<std::remove_reference_t<simd_t>>::mask_type>;
    { a != b } -> std::same_as<typename simd_traits<std::remove_reference_t<simd_t>>::mask_type>;
    { a < b } -> std::same_as<typename simd_traits<std::remove_reference_t<simd_t>>::mask_type>;
    { a > b } -> std::same_as<typename simd_traits<std::remove_reference_t<simd_t>>::mask_type>;
    { a <= b } -> std::same_as<typename simd_traits<std::remove_reference_t<simd_t>>::mask_type>;
    { a >= b } -> std::same_as<typename simd_traits<std::remove_reference_t<simd_t>>::mask_type>;

    // require arithmetic operators
    { a + b } -> std::same_as<std::remove_reference_t<simd_t>>;
    { a - b } -> std::same_as<std::remove_reference_t<simd_t>>;
    { a * b } -> std::same_as<std::remove_reference_t<simd_t>>;
    { a / b } -> std::same_as<std::remove_reference_t<simd_t>>;
    { a += b } -> std::same_as<std::remove_reference_t<simd_t> &>;
    { a -= b } -> std::same_as<std::remove_reference_t<simd_t> &>;
    { a *= b } -> std::same_as<std::remove_reference_t<simd_t> &>;
    { a /= b } -> std::same_as<std::remove_reference_t<simd_t> &>;
};
//!\endcond

} // namespace seqan::simd::detail

namespace seqan::simd
{

/*!\interface seqan::simd::simd_concept <>
 * \brief The generic simd concept.
 * \ingroup utility_simd
 *
 * \details
 *
 * seqan::simd::simd_concept checks whether a given type is a simd type. One of the prerequisites is
 * that seqan::simd::simd_traits is defined for this type.
 *
 * \if DEV
 * \todo Simplify concept to the seqan::simd::detail::simd_conceptonce gcc bug is fixed
 * \endif
 */
//!\cond
template <typename simd_t>
concept simd_concept = !std::is_pointer_v<std::decay_t<simd_t>> && detail::simd_concept<simd_t>;
//!\endcond

/*!\interface seqan::simd::simd_index <>
 * \brief Refines the seqan::simd::simd_concept requiring the underlying scalar type to model std::integral.
 * \ingroup utility_simd
 *
 * \details
 *
 * seqan::simd::simd_index checks whether a given type is a simd type and can be used to represent an index.
 */
//!\cond
template <typename t>
concept simd_index = simd::simd_concept<t> && requires () {
    requires std::integral<typename simd_traits<std::remove_reference_t<t>>::scalar_type>;
};
//!\endcond

/*!\interface seqan::simd::simd_backend <>
 * \brief A SIMD backend that provides a vector of `length` values of type `scalar_t`.
 * \ingroup utility_simd
 * \tparam backend_t The backend, a class template `backend_t<scalar_t, length>`.
 * \tparam scalar_t  The scalar type of the vector.
 * \tparam length    The number of packed values of the vector.
 *
 * \details
 *
 * A backend is selected via the last template argument of seqan::simd::simd_type, e.g.
 * `seqan::simd::simd_type_t<int16_t, 8, seqan::simd::scalar_backend>`. It models this concept if
 *
 *  * `backend_t<scalar_t, length>::type` names the vector type,
 *  * the vector type models seqan::simd::simd_concept, i.e. seqan::simd::simd_traits is specialised for it,
 *    with `scalar_type` being `scalar_t` and `length` being `length`,
 *  * the vector type is std::semiregular, value-initialisation (`type{}`) yields all zeros, it can be
 *    brace-initialised from up to `length` scalars, `operator[]` returns an assignable reference and indexing a const
 *    vector yields a value convertible to the scalar type.
 *    The generic algorithms in `<seqan/simd/algorithm.hpp>` rely only on these operations.
 *
 * Optionally, a backend specialises seqan::simd::detail::default_simd_max_length with the number of bytes of its
 * natural vector width. seqan::simd::detail::default_simd_length then gives the default length for a scalar type.
 *
 * See `docs/backends.md` for how to add a backend.
 */
namespace detail
{
//!\brief Whether `vector_t` can be brace-initialised from `sizeof...(idx)` values of `scalar_t`.
template <typename vector_t, typename scalar_t, size_t... idx>
constexpr bool brace_initialisable_from_n(std::index_sequence<idx...>) noexcept
{
    return requires (scalar_t scalar) { vector_t{((void)idx, scalar)...}; };
}
} // namespace detail

//!\cond
template <template <typename, size_t> typename backend_t, typename scalar_t, size_t length>
concept simd_backend =
    requires { typename backend_t<scalar_t, length>::type; } && simd_concept<typename backend_t<scalar_t, length>::type>
    && std::semiregular<typename backend_t<scalar_t, length>::type>
    && std::same_as<typename simd_traits<typename backend_t<scalar_t, length>::type>::scalar_type, scalar_t>
    && (simd_traits<typename backend_t<scalar_t, length>::type>::length == length)
    && detail::brace_initialisable_from_n<typename backend_t<scalar_t, length>::type, scalar_t>(
        std::make_index_sequence<length>{})
    && requires (typename backend_t<scalar_t, length>::type vector,
                 typename backend_t<scalar_t, length>::type const const_vector,
                 scalar_t scalar) {
           { vector[0] = scalar };
           { const_vector[0] } -> std::convertible_to<scalar_t>;
       };
//!\endcond

} // namespace seqan::simd
