#pragma once

#include <algorithm>
#include <flat_map>
#include <functional>
#include <iterator>
#include <numeric>
#include <random>
#include <string_view>
#include <vector>

#include "book_database.hpp"
#include "comparators.hpp"

namespace bookdb
{

template <BookContainerLike T, typename Comparator = TransparentStringLess>
auto buildAuthorHistogramFlat(const BookDatabase<T> &cont, Comparator comp = {})
{
    std::flat_map<std::string_view, std::size_t, Comparator> histogram{comp};

    for (const Book &book : cont)
        ++histogram[book.GetAuthor()];

    return histogram;
}

template <BookIterator It, BookSentinel<It> Sent>
std::flat_map<Genre, double> calculateGenreRatings(It first, Sent last)
{
    std::flat_map<Genre, double> sums;
    std::flat_map<Genre, std::size_t> counts;

    for (; first != last; ++first)
    {
        const auto &book = *first;

        sums[book.GetGenre()] += book.GetRating();
        ++counts[book.GetGenre()];
    }

    for (auto genre : sums.keys())
        sums[genre] /= static_cast<double>(counts[genre]);

    return sums;
}

template <BookContainerLike T>
std::flat_map<Genre, double> calculateGenreRatings(const BookDatabase<T> &db)
{
    return calculateGenreRatings(db.begin(), db.end());
}

template <BookContainerLike T>
double calculateAverageRating(const BookDatabase<T> &db)
{
    if (db.empty())
        return 0.0;

    const double sum = std::transform_reduce(
        db.begin(), db.end(), 0.0, std::plus<>{}, [](const Book &book) { return book.GetRating(); });

    return sum / static_cast<double>(db.size());
}

template <BookContainerLike T>
std::vector<std::reference_wrapper<const Book>> sampleRandomBooks(const BookDatabase<T> &db, std::size_t count)
{
    std::vector<std::reference_wrapper<const Book>> result;

    std::sample(db.begin(), db.end(), std::back_inserter(result), count, std::mt19937{std::random_device{}()});

    return result;
}

template <BookContainerLike T, BookComparator Comparator = comp::GreaterByRating>
    requires std::random_access_iterator<typename T::iterator>
std::vector<std::reference_wrapper<const Book>> getTopNBy(BookDatabase<T> &db, std::size_t count, Comparator comp = {})
{
    count = std::min(count, db.size());

    auto middle = std::next(db.begin(), count);

    std::partial_sort(db.begin(), middle, db.end(), comp);

    std::vector<std::reference_wrapper<const Book>> result;
    result.reserve(count);

    for (auto it = db.begin(); it != middle; ++it)
        result.emplace_back(*it);

    return result;
}

}  // namespace bookdb
