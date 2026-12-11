// SPDX-FileCopyrightText: 2026 René Rahn
// SPDX-License-Identifier: BSD-3-Clause

/*!\file
 * \brief Provides a minimal type list and a type-wise for_each for the tests.
 */

#pragma once

#include <type_traits>

namespace seqan::simd::test
{

//!\brief A list of types.
template <typename... types>
struct type_list
{};

/*!\brief Invokes `fn(std::type_identity<t>{})` for every type `t` in `type_list_t`, in order.
 * \tparam type_list_t A specialisation of seqan::simd::test::type_list.
 */
template <typename type_list_t, typename unary_function_t>
constexpr void for_each(unary_function_t && fn)
{
    [&]<typename... types>(type_list<types...>)
    {
        (fn(std::type_identity<types>{}), ...);
    }(type_list_t{});
}

} // namespace seqan::simd::test
