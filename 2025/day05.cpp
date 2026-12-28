#include "point.hpp"
#include "string.hpp"

#include <algorithm>
#include <cassert>
#include <charconv>
#include <iostream>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

template <std::integral T>
constexpr T parse_int(std::string_view str)
{
    T value{};
    const auto result = std::from_chars(str.begin(), str.end(), value);
    assert(result.ec == std::errc{});
    return value;
}

auto part1(const std::vector<Point2D<std::uint64_t>> &ranges, const std::vector<std::uint64_t> &ingredients)
{
    int result{0};
    for (const auto &ingredient : ingredients)
        for (const auto &range : ranges)
            if (ingredient >= range.x() && ingredient <= range.y())
            {
                ++result;
                break;
            }
    return result;
}

auto part2(const std::vector<Point2D<std::uint64_t>> &ranges)
{
    auto ranges_sorted = ranges;
    std::ranges::sort(ranges_sorted);

    decltype(ranges_sorted) intervals;
    intervals.reserve(ranges_sorted.size());
    intervals.push_back(ranges_sorted[0]);
    for (const auto &range : ranges_sorted | std::views::drop(1))
    {
        if (intervals.back().y() + 1 < range.x())
            intervals.push_back(range);
        else
            intervals.back().y() = std::max(intervals.back().y(), range.y());
    }

    std::uint64_t result{0};
    for (const auto &interval : intervals)
        result += interval.y() - interval.x() + 1;
    return result;
}

int main()
{
    std::ios::sync_with_stdio(false);

    std::vector<Point2D<std::uint64_t>> ranges;
    std::vector<std::uint64_t> ingredients;
    while (true)
    {
        std::string line;
        std::cin >> line;
        if (!std::cin)
            break;
        const auto segments = split_string_as_views(line, "-");
        if (segments.size() == 1)
            ingredients.push_back(parse_int<std::uint64_t>(segments[0]));
        else
        {
            assert(segments.size() == 2);
            ranges.emplace_back(parse_int<std::uint64_t>(segments[0]), parse_int<std::uint64_t>(segments[1]));
        }
    }

    std::cout << part1(ranges, ingredients) << '\n';
    std::cout << part2(ranges) << '\n';

    return 0;
}
