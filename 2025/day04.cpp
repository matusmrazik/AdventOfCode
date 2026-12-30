#include "concepts.hpp"
#include "matrix.hpp"

#include <iostream>
#include <string>
#include <vector>

constexpr char ROLL = '@';
constexpr char EMPTY = '.';

template <numeric T, std::invocable<T &> Func>
void set_surrounding_values(Matrix2D<T> &m, std::size_t row, std::size_t col, Func func)
{
    const auto row_from = row > 0 ? row - 1 : row;
    const auto row_to = row + 1 < m.rows() ? row + 1 : row;
    const auto col_from = col > 0 ? col - 1 : col;
    const auto col_to = col + 1 < m.cols() ? col + 1 : col;
    for (auto r{row_from}; r <= row_to; ++r)
        for (auto c{col_from}; c <= col_to; ++c)
            if (r != row || c != col)
                func(m[r, c]);
}

auto count_surrounding_rolls(const std::vector<std::string> &diagram)
{
    Matrix2D<int> counts{diagram.size(), diagram.at(0).size()};
    for (std::size_t row{0}; row < counts.rows(); ++row)
    {
        for (std::size_t col{0}; col < counts.cols(); ++col)
        {
            if (diagram.at(row).at(col) != ROLL)
                continue;
            set_surrounding_values(
                counts, row, col, [](auto &val)
                { ++val; }
            );
        }
    }
    for (std::size_t row{0}; row < counts.rows(); ++row)
        for (std::size_t col{0}; col < counts.cols(); ++col)
            if (diagram.at(row).at(col) != ROLL)
                counts[row, col] = -1;
    return counts;
}

auto part1(const std::vector<std::string> &diagram)
{
    const auto counts = count_surrounding_rolls(diagram);
    return counts.count_if(
        [](auto count)
        { return count >= 0 && count < 4; }
    );
}

auto part2(const std::vector<std::string> &diagram)
{
    std::size_t result{0};
    auto counts = count_surrounding_rolls(diagram);
    while (true)
    {
        std::size_t found{0};
        for (std::size_t row{0}; row < counts.rows(); ++row)
        {
            for (std::size_t col{0}; col < counts.cols(); ++col)
            {
                if (counts[row, col] < 0 || counts[row, col] >= 4)
                    continue;
                set_surrounding_values(
                    counts, row, col, [](auto &val)
                    { --val; }
                );
                counts[row, col] = -1;
                ++found;
            }
        }
        if (found == 0)
            break;
        result += found;
    }
    return result;
}

int main()
{
    std::ios::sync_with_stdio(false);

    std::vector<std::string> diagram;
    while (true)
    {
        std::string line;
        std::cin >> line;
        if (!std::cin)
            break;
        diagram.emplace_back(std::move(line));
    }

    std::cout << part1(diagram) << '\n';
    std::cout << part2(diagram) << '\n';

    return 0;
}
