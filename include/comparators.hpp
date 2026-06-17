#pragma once

#include "book.hpp"

namespace bookdb::comp
{

// LessBy
struct LessByTitle
{
    bool operator()(const Book &lhs, const Book &rhs) const { return lhs.GetTitle() < rhs.GetTitle(); }
};

struct LessByAuthor
{
    bool operator()(const Book &lhs, const Book &rhs) const { return lhs.GetAuthor() < rhs.GetAuthor(); }
};

struct LessByYear
{
    bool operator()(const Book &lhs, const Book &rhs) const { return lhs.GetYear() < rhs.GetYear(); }
};

struct LessByGenre
{
    bool operator()(const Book &lhs, const Book &rhs) const { return lhs.GetGenre() < rhs.GetGenre(); }
};

struct LessByRating
{
    bool operator()(const Book &lhs, const Book &rhs) const { return lhs.GetRating() < rhs.GetRating(); }
};

struct LessByReadCount
{
    bool operator()(const Book &lhs, const Book &rhs) const { return lhs.GetReadCount() < rhs.GetReadCount(); }
};

// GreaterBy
struct GreaterByTitle
{
    bool operator()(const Book &lhs, const Book &rhs) const { return LessByTitle{}(rhs, lhs); }
};

struct GreaterByAuthor
{
    bool operator()(const Book &lhs, const Book &rhs) const { return LessByAuthor{}(rhs, lhs); }
};

struct GreaterByYear
{
    bool operator()(const Book &lhs, const Book &rhs) const { return LessByYear{}(rhs, lhs); }
};

struct GreaterByGenre
{
    bool operator()(const Book &lhs, const Book &rhs) const { return LessByGenre{}(rhs, lhs); }
};

struct GreaterByRating
{
    bool operator()(const Book &lhs, const Book &rhs) const { return LessByRating{}(rhs, lhs); }
};

struct GreaterByReadCount
{
    bool operator()(const Book &lhs, const Book &rhs) const { return LessByReadCount{}(rhs, lhs); }
};

}  // namespace bookdb::comp