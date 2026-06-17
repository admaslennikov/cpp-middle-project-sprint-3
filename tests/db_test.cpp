#include <algorithm>
#include <gtest/gtest.h>
#include <string>
#include <type_traits>
#include <vector>

#include "book_database.hpp"
#include "comparators.hpp"
#include "filters.hpp"
#include "statsistics.hpp"

using namespace bookdb;

// Book Database
TEST(BookDatabaseTest, EmplaceBack)
{
    BookDatabase db;

    db.EmplaceBack("1984", "George Orwell", 1949, Genre::SciFi, 4, 190);

    ASSERT_EQ(db.size(), 1);
    EXPECT_EQ(db.front().GetTitle(), "1984");
    EXPECT_EQ(db.front().GetAuthor(), "George Orwell");
    EXPECT_EQ(db.front().GetGenre(), Genre::SciFi);

    EXPECT_EQ(db.GetAuthors().size(), 1);
    EXPECT_TRUE(db.GetAuthors().contains("George Orwell"));
}

TEST(BookDatabaseTest, EmplaceBackGenreAsString)
{
    BookDatabase db;

    db.EmplaceBack("The Hobbit", "J.R.R.Tolkien", 1937, "Fiction", 4.9, 203);

    ASSERT_EQ(db.size(), 1);
    EXPECT_EQ(db.front().GetGenre(), Genre::Fiction);
}

TEST(BookDatabaseTest, EmplaceBackSameAuthorMultipleBooks)
{
    BookDatabase db;

    db.EmplaceBack("1984", "George Orwell", 1949, Genre::SciFi, 4.8, 190);
    db.EmplaceBack("Animal Farm", "George Orwell", 1945, Genre::Fiction, 4.4, 143);

    EXPECT_EQ(db.size(), 2);
    EXPECT_EQ(db.GetAuthors().size(), 1);
    EXPECT_TRUE(db.GetAuthors().contains(std::string_view{"George Orwell"}));
}

TEST(BookDatabaseTest, InitializerListConstructor)
{
    BookDatabase db{Book{"1984", "George Orwell", 1949, Genre::SciFi, 4.8, 190},
                    Book{"Dune", "Frank Herbert", 1965, Genre::SciFi, 4.9, 300}};

    EXPECT_EQ(db.size(), 2);
    EXPECT_EQ(db.GetAuthors().size(), 2);
    EXPECT_TRUE(db.GetAuthors().contains("George Orwell"));
    EXPECT_TRUE(db.GetAuthors().contains("Frank Herbert"));
}

TEST(BookDatabaseTest, EmptyDatabase)
{
    BookDatabase db;

    EXPECT_TRUE(db.empty());
    EXPECT_EQ(db.size(), 0);
    EXPECT_EQ(db.begin(), db.end());
    EXPECT_TRUE(db.GetBooks().empty());
    EXPECT_TRUE(db.GetAuthors().empty());
    EXPECT_TRUE(calculateGenreRatings(db).empty());
    EXPECT_DOUBLE_EQ(calculateAverageRating(db), 0.0);
}

TEST(BookDatabaseTest, ClearDatabase)
{
    BookDatabase db;

    db.EmplaceBack("1984", "George Orwell", 1949, Genre::SciFi, 4.8, 190);
    db.Clear();

    EXPECT_TRUE(db.empty());
    EXPECT_TRUE(db.GetBooks().empty());
    EXPECT_TRUE(db.GetAuthors().empty());
    EXPECT_TRUE(calculateGenreRatings(db).empty());
    EXPECT_DOUBLE_EQ(calculateAverageRating(db), 0.0);
}

TEST(BookDatabaseTest, TypeAliases)
{
    using DB = BookDatabase<>;

    static_assert(std::same_as<DB::value_type, Book>);
    static_assert(std::same_as<DB::iterator, std::vector<Book>::iterator>);
    static_assert(std::same_as<DB::const_iterator, std::vector<Book>::const_iterator>);
    static_assert(std::same_as<DB::size_type, std::vector<Book>::size_type>);
}

TEST(BookDatabaseTest, LargeInput)
{
    BookDatabase db;

    for (int i = 0; i < 10000; ++i)
    {
        db.EmplaceBack(
            "Book " + std::to_string(i), "Author " + std::to_string(i % 100), 1900 + i % 125, Genre::SciFi, 4.0, i);
    }

    EXPECT_EQ(db.size(), 10000);
    EXPECT_EQ(db.GetAuthors().size(), 100);

    auto hist = buildAuthorHistogramFlat(db);
    EXPECT_EQ(hist.size(), 100);
}

TEST(FiltersTest, BasicPredicates)
{
    Book book{"Dune", "Frank Herbert", 1965, Genre::SciFi, 4.9, 300};

    EXPECT_TRUE(YearBetween(1900, 2000)(book));
    EXPECT_TRUE(RatingAbove(4.5)(book));
    EXPECT_TRUE(GenreIs(Genre::SciFi)(book));

    EXPECT_FALSE(YearBetween(2000, 2020)(book));
    EXPECT_FALSE(RatingAbove(5.0)(book));
    EXPECT_FALSE(GenreIs(Genre::Biography)(book));
}

TEST(FiltersTest, AllOfAndAnyOf)
{
    BookDatabase db;

    db.EmplaceBack("Dune", "Frank Herbert", 1965, Genre::SciFi, 4.9, 300);
    db.EmplaceBack("1984", "George Orwell", 1949, Genre::SciFi, 4.8, 190);
    db.EmplaceBack("Animal Farm", "George Orwell", 1945, Genre::Fiction, 4.4, 143);
    db.EmplaceBack("Steve Jobs", "Walter Isaacson", 2011, Genre::Biography, 4.6, 120);

    auto sciFiAfter1950WithHighRating = all_of(GenreIs(Genre::SciFi), YearBetween(1950, 2000), RatingAbove(4.5));
    auto resultAll = filterBooks(db.begin(), db.end(), sciFiAfter1950WithHighRating);

    ASSERT_EQ(resultAll.size(), 1);
    EXPECT_EQ(resultAll[0].get().GetTitle(), "Dune");

    auto fictionOrBiography = any_of(GenreIs(Genre::Fiction), GenreIs(Genre::Biography));
    auto resultAny = filterBooks(db.begin(), db.end(), fictionOrBiography);

    ASSERT_EQ(resultAny.size(), 2);
    EXPECT_EQ(resultAny[0].get().GetTitle(), "Animal Farm");
    EXPECT_EQ(resultAny[1].get().GetTitle(), "Steve Jobs");
}

TEST(FiltersTest, FilterBooksReturnsReferences)
{
    BookDatabase db;

    db.EmplaceBack("1984", "George Orwell", 1949, Genre::SciFi, 4.8, 190);
    db.EmplaceBack("Animal Farm", "George Orwell", 1945, Genre::Fiction, 4.4, 143);
    db.EmplaceBack("Dune", "Frank Herbert", 1965, Genre::SciFi, 4.9, 300);

    auto result = filterBooks(db.begin(), db.end(), GenreIs(Genre::SciFi));

    ASSERT_EQ(result.size(), 2);
    EXPECT_EQ(result[0].get().GetTitle(), "1984");
    EXPECT_EQ(result[1].get().GetTitle(), "Dune");
}

TEST(StatisticsTest, AuthorHistogram)
{
    BookDatabase db;

    db.EmplaceBack("1984", "George Orwell", 1949, Genre::SciFi, 4.8, 190);
    db.EmplaceBack("Animal Farm", "George Orwell", 1945, Genre::Fiction, 4.4, 143);
    db.EmplaceBack("Dune", "Frank Herbert", 1965, Genre::SciFi, 4.9, 300);

    auto hist = buildAuthorHistogramFlat(db);

    EXPECT_EQ(hist["George Orwell"], 2);
    EXPECT_EQ(hist["Frank Herbert"], 1);
}

TEST(StatisticsTest, GenreRatings)
{
    BookDatabase db;

    db.EmplaceBack("A", "Author1", 2000, Genre::SciFi, 4.0, 10);
    db.EmplaceBack("B", "Author2", 2001, Genre::SciFi, 5.0, 20);
    db.EmplaceBack("C", "Author3", 2002, Genre::Fiction, 3.0, 30);

    auto ratings = calculateGenreRatings(db.begin(), db.end());

    EXPECT_DOUBLE_EQ(ratings[Genre::SciFi], 4.5);
    EXPECT_DOUBLE_EQ(ratings[Genre::Fiction], 3.0);
}

TEST(StatisticsTest, AverageRating)
{
    BookDatabase db;

    db.EmplaceBack("A", "Author1", 2000, Genre::SciFi, 4.0, 10);
    db.EmplaceBack("B", "Author2", 2001, Genre::Fiction, 5.0, 20);

    EXPECT_DOUBLE_EQ(calculateAverageRating(db), 4.5);
}

TEST(StatisticsTest, SampleRandomBooks)
{
    BookDatabase db;

    db.EmplaceBack("A", "Author1", 2000, Genre::SciFi, 4.0, 10);
    db.EmplaceBack("B", "Author2", 2001, Genre::Fiction, 5.0, 20);

    auto oversizedSample = sampleRandomBooks(db, 10);

    EXPECT_EQ(oversizedSample.size(), 2);

    db.EmplaceBack("C", "Author3", 2002, Genre::Mystery, 4.5, 30);
    db.EmplaceBack("D", "Author4", 2003, Genre::Biography, 4.8, 40);

    auto sample = sampleRandomBooks(db, 3);

    EXPECT_EQ(sample.size(), 3);
}

TEST(StatisticsTest, GetTopNByRating)
{
    BookDatabase db;

    db.EmplaceBack("Low", "A", 2000, Genre::Fiction, 3.0, 10);
    db.EmplaceBack("High", "B", 2001, Genre::SciFi, 5.0, 20);
    db.EmplaceBack("Mid", "C", 2002, Genre::Mystery, 4.0, 30);

    auto top = getTopNBy(db, 2);

    ASSERT_EQ(top.size(), 2);
    EXPECT_EQ(top[0].get().GetTitle(), "High");
    EXPECT_EQ(top[1].get().GetTitle(), "Mid");
}