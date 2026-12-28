#ifndef __AOC_POINT_HPP__
#define __AOC_POINT_HPP__

#include "concepts.hpp"

#include <compare>
#include <stdexcept>
#include <type_traits>

template <std::size_t N, numeric T>
class Point
{
    static_assert(N > 1, "Point must have at least 2 values");

public:
    using value_type = T;

    template <std::convertible_to<T>... Ts>
        requires(sizeof...(Ts) <= N)
    constexpr Point(Ts &&...values)
        : data{static_cast<T>(std::forward<Ts>(values))...}
    {
    }

    constexpr Point(const Point &) = default;
    constexpr Point &operator=(const Point &) = default;

    constexpr Point(Point &&) = default;
    constexpr Point &operator=(Point &&) = default;

    constexpr ~Point() = default;

    template <numeric U>
    constexpr operator Point<N, U>() const
    {
        Point<N, U> p;
        for (std::size_t i{0}; i < N; ++i)
            p[i] = static_cast<U>(data[i]);
        return p;
    }

    template <numeric U>
    constexpr auto operator<=>(const Point<N, U> &p) const
    {
        auto ord = std::compare_three_way_result_t<T, U>::equivalent;
        for (std::size_t i{0}; i < N; ++i)
        {
            ord = data[i] <=> p[i];
            if (ord != decltype(ord)::equivalent)
                return ord;
        }
        return ord;
    }

    template <numeric U>
    constexpr bool operator==(const Point<N, U> &p) const
    {
        return ((*this) <=> p) == std::compare_three_way_result_t<T, U>::equivalent;
    }

    template <numeric U>
    constexpr Point<N, std::common_type_t<T, U>> operator+(const Point<N, U> &other) const
    {
        Point<N, std::common_type_t<T, U>> p;
        for (std::size_t i{0}; i < N; ++i)
            p[i] = data[i] + other[i];
        return p;
    }

    template <numeric U>
    constexpr Point &operator+=(const Point<N, U> &other)
    {
        for (std::size_t i{0}; i < N; ++i)
            data[i] += other[i];
        return *this;
    }

    template <numeric U>
    constexpr Point<N, std::common_type_t<T, U>> operator-(const Point<N, U> &other) const
    {
        Point<N, std::common_type_t<T, U>> p;
        for (std::size_t i{0}; i < N; ++i)
            p[i] = data[i] - other[i];
        return p;
    }

    template <numeric U>
    constexpr Point &operator-=(const Point<N, U> &other)
    {
        for (std::size_t i{0}; i < N; ++i)
            data[i] -= other[i];
        return *this;
    }

    constexpr auto &operator[](this auto &&self, std::size_t pos)
    {
        return std::forward_like<decltype(self)>(self.data[pos]);
    }

    constexpr auto &at(this auto &&self, std::size_t pos)
    {
        if (pos >= N)
            throw std::out_of_range{"Point out of range access"};
        return self[pos];
    }

    constexpr auto &x(this auto &&self)
    {
        return self[0];
    }

    constexpr auto &y(this auto &&self)
    {
        return self[1];
    }

    constexpr auto &z(this auto &&self)
        requires(N > 2)
    {
        return self[2];
    }

    constexpr std::size_t size() const noexcept
    {
        return N;
    }

private:
    T data[N];
};

template <numeric T>
using Point2D = Point<2, T>;

template <typename T, typename... Ts>
Point(T, Ts...) -> Point<1 + sizeof...(Ts), std::common_type_t<T, Ts...>>;

#endif // __AOC_POINT_HPP__
