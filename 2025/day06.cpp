#include "string.hpp"

#include <cassert>
#include <charconv>
#include <functional>
#include <iostream>
#include <numeric>
#include <string>
#include <string_view>
#include <vector>

struct Problem
{
    std::vector<std::uint64_t> numbers;
    bool add = false;

    constexpr auto solve() const
    {
        using T = decltype(numbers)::value_type;
        if (add)
            return std::accumulate(numbers.begin(), numbers.end(), T{0}, std::plus<T>{});
        return std::accumulate(numbers.begin(), numbers.end(), T{1}, std::multiplies<T>{});
    }
};

template <std::integral T>
constexpr T parse_int(std::string_view str)
{
    T value{};
    const auto result = std::from_chars(str.begin(), str.end(), value);
    assert(result.ec == std::errc{});
    return value;
}

auto part1(const std::vector<std::string> &lines)
{
    std::vector<Problem> problems;
    for (const auto &line : lines)
    {
        const auto segments = split_string_as_views(line);
        if (problems.empty())
            problems.resize(segments.size());
        assert(segments.size() == problems.size());
        if (segments[0] == "+" || segments[0] == "*")
        {
            for (std::size_t i{0}; i < segments.size(); ++i)
                problems[i].add = segments[i] == "+";
        }
        else
        {
            for (std::size_t i{0}; i < segments.size(); ++i)
                problems[i].numbers.push_back(parse_int<std::uint64_t>(segments[i]));
        }
    }

    std::uint64_t result{0};
    for (const auto &problem : problems)
        result += problem.solve();
    return result;
}

auto part2(const std::vector<std::string> &lines)
{
    std::vector<Problem> problems;
    for (std::size_t i{0}; i < lines.back().size(); ++i)
    {
        if (lines.back()[i] == '+')
            problems.emplace_back().add = true;
        else if (lines.back()[i] == '*')
            problems.emplace_back().add = false;

        std::uint64_t value{0};
        for (std::size_t j{0}; j + 1 < lines.size(); ++j)
        {
            if (lines[j][i] < '0' || lines[j][i] > '9')
            {
                if (value)
                    break;
                else
                    continue;
            }
            value = value * 10 + (lines[j][i] - '0');
        }
        if (value)
            problems.back().numbers.push_back(value);
    }

    std::uint64_t result{0};
    for (const auto &problem : problems)
        result += problem.solve();
    return result;
}

int main()
{
    std::ios::sync_with_stdio(false);

    std::vector<std::string> lines;
    while (true)
    {
        std::string line;
        std::getline(std::cin, line);
        if (!std::cin)
            break;
        lines.emplace_back(std::move(line));
    }

    std::cout << part1(lines) << '\n';
    std::cout << part2(lines) << '\n';

    return 0;
}
