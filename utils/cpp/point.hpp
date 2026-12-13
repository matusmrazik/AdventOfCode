#ifndef __AOC_POINT_HPP__
#define __AOC_POINT_HPP__

#include "concepts.hpp"

#include <format>
#include <iostream>

template <numeric T>
struct Point2D
{
    using value_type = T;

    T x, y;

    template <numeric U>
    constexpr operator Point2D<U>() const
    {
        return {static_cast<U>(this->x), static_cast<U>(this->y)};
    }

    constexpr auto operator<=>(const Point2D &) const = default;

    constexpr Point2D operator+(const Point2D &other) const
    {
        return {this->x + other.x, this->y + other.y};
    }

    constexpr Point2D operator-(const Point2D &other) const
    {
        return {this->x - other.x, this->y - other.y};
    }
};

template <numeric T>
std::ostream &operator<<(std::ostream &os, const Point2D<T> &p)
{
    return os << p.x << ',' << p.y;
}

template <numeric T>
struct std::formatter<Point2D<T>>
{
    constexpr std::format_parse_context::iterator
    parse(std::format_parse_context &ctx)
    {
        auto it = ctx.begin();
        while (it != ctx.end() && *it != '}')
            ++it;
        return it;
    }

    std::format_context::iterator
    format(const Point2D<T> &p, std::format_context &ctx) const
    {
        return std::format_to(ctx.out(), "{},{}", p.x, p.y);
    }
};

#endif // __AOC_POINT_HPP__
