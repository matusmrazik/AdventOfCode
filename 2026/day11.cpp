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

struct Instruction
{
    bool add; // true for '+', false for '-'
    std::int64_t operand;

    bool has_condition = false;
    bool condition_lower; // true for '<', false for '>'
    std::int64_t condition_value;

    constexpr std::int64_t operator()(std::int64_t value) const
    {
        if (has_condition)
        {
            const bool result = condition_lower ? value < condition_value : value > condition_value;
            if (!result)
                return value;
        }
        return add ? value + operand : operand - value;
    }

    auto reverse(const std::vector<Point2D<std::int64_t>> &values) const
    {
        std::vector<Point2D<std::int64_t>> result;
        result.reserve(values.size() << 1);

        for (const auto &val : values)
        {
            const Point2D oper{operand, operand};
            auto rev = add ? val - oper : oper - val;
            if (rev.x() > rev.y())
                rev.x() = std::exchange(rev.y(), rev.x());

            if (!has_condition)
            {
                result.emplace_back(rev);
                continue;
            }
            if (condition_lower)
            {
                if (condition_value > rev.x())
                    result.emplace_back(rev.x(), std::min(rev.y(), condition_value - 1));
                if (condition_value - 1 < val.y())
                    result.emplace_back(std::max(val.x(), condition_value), val.y());
            }
            else
            {
                if (condition_value < rev.y())
                    result.emplace_back(std::max(rev.x(), condition_value + 1), rev.y());
                if (condition_value + 1 > val.x())
                    result.emplace_back(val.x(), std::min(val.y(), condition_value));
            }
        }

        return result;
    }
};

auto part1(const std::vector<Instruction> &instructions)
{
    std::int64_t value = 2026;
    for (const auto &instr : instructions)
        value = instr(value);
    return value;
}

auto part2(const std::vector<Instruction> &instructions)
{
    std::vector<Point2D<std::int64_t>> intervals{{2026, 2026}};
    for (const auto &instr : instructions | std::views::reverse)
    {
        auto new_intervals = instr.reverse(intervals);
        intervals.clear();
        intervals.reserve(new_intervals.size());
        std::ranges::sort(new_intervals);
        intervals.push_back(new_intervals[0]);
        for (const auto &inter : new_intervals | std::views::drop(1))
        {
            if (intervals.back().y() + 1 < inter.x())
                intervals.push_back(inter);
            else
                intervals.back().y() = std::max(intervals.back().y(), inter.y());
        }
    }

    std::int64_t result{0};
    for (const auto &val : intervals)
        result += val.y() - val.x() + 1;

    return result;
}

int main()
{
    std::ios::sync_with_stdio(false);

    std::vector<Instruction> instructions;
    while (true)
    {
        std::string line;
        std::getline(std::cin, line);
        if (!std::cin)
            break;

        Instruction instr{};
        const auto segments = split_string_as_views(line);
        assert(segments.size() >= 5);
        assert(segments[0] == "acc");
        assert(segments[1] == "=");
        if (segments[3] == "+")
        {
            assert(segments[2] == "acc");
            instr.add = true;
            instr.operand = parse_int<std::int64_t>(segments[4]);
        }
        else
        {
            assert(segments[3] == "-");
            assert(segments[4] == "acc");
            instr.add = false;
            instr.operand = parse_int<std::int64_t>(segments[2]);
        }
        if (segments.size() > 5)
        {
            assert(segments.size() == 9);
            assert(segments[5] == "if");
            assert(segments[6] == "acc");
            instr.has_condition = true;
            if (segments[7] == "<")
            {
                instr.condition_lower = true;
            }
            else
            {
                assert(segments[7] == ">");
                instr.condition_lower = false;
            }
            instr.condition_value = parse_int<std::int64_t>(segments[8]);
        }
        instructions.emplace_back(std::move(instr));
    }

    std::cout << part1(instructions) << '\n';
    std::cout << part2(instructions) << '\n';

    return 0;
}
