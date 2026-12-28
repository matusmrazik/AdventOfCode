#ifndef __AOC_POINT_PRINT_HPP__
#define __AOC_POINT_PRINT_HPP__

#include "point.hpp"

#include <format>
#include <iostream>

template <std::size_t N, numeric T>
std::ostream &operator<<(std::ostream &os, const Point<N, T> &p)
{
    for (std::size_t i{0}; i < N; ++i)
        os << (i == 0 ? "" : ",") << p[i];
    return os;
}

template <std::size_t N, numeric T>
struct std::formatter<Point<N, T>>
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
    format(const Point<N, T> &p, std::format_context &ctx) const
    {
        auto out = ctx.out();
        for (std::size_t i{0}; i < N; ++i)
            out = std::format_to(out, "{}{}", i == 0 ? "" : ",", p[i]);
        return out;
    }
};

#endif // __AOC_POINT_PRINT_HPP__
