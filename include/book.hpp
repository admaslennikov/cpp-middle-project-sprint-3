#pragma once

#include <format>
#include <stdexcept>
#include <string_view>

namespace bookdb
{

enum class Genre
{
    Fiction,
    NonFiction,
    SciFi,
    Biography,
    Mystery,
    Unknown
};

constexpr Genre GenreFromString(std::string_view genre_str)
{
    if (genre_str == "Fiction")
        return Genre::Fiction;
    if (genre_str == "NonFiction")
        return Genre::NonFiction;
    if (genre_str == "SciFi")
        return Genre::SciFi;
    if (genre_str == "Biography")
        return Genre::Biography;
    if (genre_str == "Mystery")
        return Genre::Mystery;

    return Genre::Unknown;
}

constexpr std::string_view GenreToString(Genre genre)
{
    switch (genre)
    {
    case Genre::Fiction:
        return "Fiction";
    case Genre::NonFiction:
        return "NonFiction";
    case Genre::SciFi:
        return "SciFi";
    case Genre::Biography:
        return "Biography";
    case Genre::Mystery:
        return "Mystery";
    case Genre::Unknown:
        return "Unknown";
    }

    return "Unknown";
}

struct Book
{
public:
    constexpr Book(
        std::string_view title, std::string_view author, int year, Genre genre, double rating, int read_count)
        : m_title(title), m_author(author), m_year(year), m_genre(genre), m_rating(rating), m_read_count(read_count)
    {
    }

    constexpr Book(std::string_view title,
                   std::string_view author,
                   int year,
                   std::string_view genre_str,
                   double rating,
                   int read_count)
        : Book(title, author, year, GenreFromString(genre_str), rating, read_count)
    {
    }

    const std::string &GetTitle() const { return m_title; }
    std::string_view GetAuthor() const { return m_author; }
    int GetYear() const { return m_year; }
    Genre GetGenre() const { return m_genre; }
    double GetRating() const { return m_rating; }
    int GetReadCount() const { return m_read_count; }

private:
    std::string m_title;
    // string_view для экономии памяти, чтобы ссылаться на оригинальную строку, хранящуюся в другом контейнере
    std::string_view m_author;

    int m_year;
    Genre m_genre;
    double m_rating;
    int m_read_count;
};
}  // namespace bookdb

namespace std
{
template <>
struct formatter<bookdb::Genre, char>
{
    template <typename FormatContext>
    auto format(const bookdb::Genre g, FormatContext &fc) const
    {
        std::string genre_str;

        // clang-format off
        using bookdb::Genre;
        switch (g) {
            case Genre::Fiction:    genre_str = "Fiction"; break;
            case Genre::Mystery:    genre_str = "Mystery"; break;
            case Genre::NonFiction: genre_str = "NonFiction"; break;
            case Genre::SciFi:      genre_str = "SciFi"; break;
            case Genre::Biography:  genre_str = "Biography"; break;
            case Genre::Unknown:    genre_str = "Unknown"; break;
            default:
                throw logic_error{"Unsupported bookdb::Genre"};
            }
        // clang-format on
        return format_to(fc.out(), "{}", genre_str);
    }

    constexpr auto parse(format_parse_context &ctx)
    {
        return ctx.begin();  // Просто игнорируем пользовательский формат
    }
};

template <>
struct formatter<bookdb::Book, char>
{
    constexpr auto parse(format_parse_context &ctx) { return ctx.begin(); }

    template <typename FormatContext>
    auto format(const bookdb::Book &book, FormatContext &fc) const
    {
        return format_to(fc.out(),
                         R"("{}" by {}, {}, {}, rating: {}, read count: {})",
                         book.GetTitle(),
                         book.GetAuthor(),
                         book.GetYear(),
                         book.GetGenre(),
                         book.GetRating(),
                         book.GetReadCount());
    }
};

}  // namespace std
