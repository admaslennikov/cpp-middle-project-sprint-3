#pragma once

#include <algorithm>
#include <functional>
#include <vector>

#include "book.hpp"
#include "concepts.hpp"

namespace bookdb
{

constexpr auto YearBetween(int from, int to)
{
    return [from, to](const Book &book) { return book.GetYear() >= from && book.GetYear() <= to; };
}

constexpr auto RatingAbove(double rating)
{
    return [rating](const Book &book) { return book.GetRating() > rating; };
}

constexpr auto GenreIs(Genre genre)
{
    return [genre](const Book &book) { return book.GetGenre() == genre; };
}

template <typename... Predicates>
constexpr auto all_of(Predicates... predicates)
{
    return [=](const Book &book) { return (predicates(book) && ...); };
}

template <typename... Predicates>
constexpr auto any_of(Predicates... predicates)
{
    return [=](const Book &book) { return (predicates(book) || ...); };
}

template <BookIterator It, BookSentinel<It> Sent, BookPredicate Pred>
std::vector<std::reference_wrapper<const Book>> filterBooks(It first, Sent last, Pred pred)
{
    std::vector<std::reference_wrapper<const Book>> result;

    std::for_each(first,
                  last,
                  [&result, pred](const Book &book)
                  {
                      if (pred(book))
                          result.emplace_back(book);
                  });

    return result;
}

}  // namespace bookdb