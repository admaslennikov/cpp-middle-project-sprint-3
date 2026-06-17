#pragma once

#include <concepts>
#include <iterator>
#include <string_view>

#include "book.hpp"

namespace bookdb
{

template <typename I>
concept BookIterator =
    std::input_iterator<I> && std::same_as<std::remove_cvref_t<typename std::iterator_traits<I>::value_type>, Book>;

template <typename S, typename I>
concept BookSentinel = BookIterator<I> && std::sentinel_for<S, I>;

template <typename P>
concept BookPredicate = std::predicate<P, const Book &>;

template <typename C>
concept BookComparator = std::strict_weak_order<C, const Book &, const Book &>;

template <typename T>
concept BookContainerLike = requires(T container,
                                     std::string_view title,
                                     std::string_view author,
                                     int year,
                                     Genre genre,
                                     std::string_view genre_str,
                                     double rating,
                                     int read_count) {
    { container.begin() } -> BookIterator;
    { container.end() } -> BookSentinel<decltype(container.begin())>;

    container.emplace_back(title, author, year, genre, rating, read_count);
    container.emplace_back(title, author, year, genre_str, rating, read_count);
};

}  // namespace bookdb