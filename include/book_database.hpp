#pragma once

#include <string>
#include <string_view>
#include <unordered_set>
#include <utility>
#include <vector>

#include "book.hpp"
#include "concepts.hpp"
#include "heterogeneous_lookup.hpp"

namespace bookdb
{

template <BookContainerLike BookContainer = std::vector<Book>>
class BookDatabase
{
public:
    // Type aliases
    using value_type = Book;
    using size_type = typename BookContainer::size_type;

    using iterator = typename BookContainer::iterator;
    using const_iterator = typename BookContainer::const_iterator;

    using reference = typename BookContainer::reference;
    using const_reference = typename BookContainer::const_reference;

    using AuthorContainer = std::unordered_set<std::string, TransparentStringHash, TransparentStringEqual>;

    BookDatabase() = default;
    BookDatabase(std::initializer_list<Book> books)
    {
        for (const Book &book : books)
            PushBack(book);
    }

    void Clear()
    {
        m_books.clear();
        m_authors.clear();
    }

    // Standard container interface methods
    iterator begin() { return m_books.begin(); }
    const_iterator begin() const { return m_books.begin(); }
    const_iterator cbegin() const { return m_books.cbegin(); }

    iterator end() { return m_books.end(); }
    const_iterator end() const { return m_books.end(); }
    const_iterator cend() const { return m_books.cend(); }

    bool empty() const { return m_books.empty(); }
    size_type size() const { return m_books.size(); }

    reference front() { return m_books.front(); }
    const_reference front() const { return m_books.front(); }

    reference back() { return m_books.back(); }
    const_reference back() const { return m_books.back(); }

    void
    EmplaceBack(std::string_view title, std::string_view author, int year, Genre genre, double rating, int read_count)
    {
        auto it = m_authors.insert(std::string(author)).first;

        m_books.emplace_back(title, std::string_view{*it}, year, genre, rating, read_count);
    }

    void EmplaceBack(std::string_view title,
                     std::string_view author,
                     int year,
                     std::string_view genre_str,
                     double rating,
                     int read_count)
    {
        EmplaceBack(title, author, year, GenreFromString(genre_str), rating, read_count);
    }

    void PushBack(const Book &book)
    {
        EmplaceBack(
            book.GetTitle(), book.GetAuthor(), book.GetYear(), book.GetGenre(), book.GetRating(), book.GetReadCount());
    }

    const BookContainer &GetBooks() const { return m_books; }
    const AuthorContainer &GetAuthors() const { return m_authors; }

private:
    BookContainer m_books;
    AuthorContainer m_authors;
};

}  // namespace bookdb

namespace std
{
template <>
struct formatter<bookdb::BookDatabase<std::vector<bookdb::Book>>>
{
    template <typename FormatContext>
    auto format(const bookdb::BookDatabase<std::vector<bookdb::Book>> &db, FormatContext &fc) const
    {
        format_to(fc.out(), "BookDatabase (size = {}): ", db.size());

        format_to(fc.out(), "Books:\n");

        for (const auto &book : db.GetBooks())
            format_to(fc.out(), "- {}\n", book);

        format_to(fc.out(), "Authors:\n");

        for (const auto &author : db.GetAuthors())
            format_to(fc.out(), "- {}\n", author);

        return fc.out();
    }

    constexpr auto parse(format_parse_context &ctx)
    {
        return ctx.begin();  // Просто игнорируем пользовательский формат
    }
};
}  // namespace std
