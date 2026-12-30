#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

constexpr char EMPTY = '.';
constexpr char TREE = '#';

int part1(const std::vector<std::string> &map)
{
    const auto rows = map.size();
    const auto cols = map.at(0).size();

    int count{0};
    for (std::size_t r{0}; r < rows; ++r)
    {
        for (std::size_t c{0}; c < cols; ++c)
        {
            if (map.at(r).at(c) == EMPTY)
                continue;

            const auto max_square_size = std::min(rows - r, cols - c);
            for (std::size_t q{1}; q < max_square_size; ++q)
            {
                if (
                    map.at(r).at(c + q) == TREE &&
                    map.at(r + q).at(c) == TREE &&
                    map.at(r + q).at(c + q) == TREE
                )
                    ++count;
            }
        }
    }

    return count;
}

int part2(const std::vector<std::string> &map)
{
    const auto rows = map.size();
    const auto cols = map.at(0).size();

    int count{0};
    for (std::size_t r{0}; r < rows; ++r)
    {
        for (std::size_t c{0}; c < cols; ++c)
        {
            if (map.at(r).at(c) == EMPTY)
                continue;

            for (std::size_t rq{0}; rq < rows - r; ++rq)
            {
                for (std::size_t cq{1}; cq < cols - c; ++cq)
                {
                    if (r + rq + cq >= rows || c + cq < rq)
                        continue;
                    if (r + cq >= rows || c < rq)
                        continue;
                    if (
                        map.at(r + rq).at(c + cq) == TREE &&
                        map.at(r + rq + cq).at(c + cq - rq) == TREE &&
                        map.at(r + cq).at(c - rq) == TREE
                    )
                        ++count;
                }
            }
        }
    }

    return count;
}

int main()
{
    std::ios::sync_with_stdio(false);

    std::vector<std::string> map;
    while (std::cin)
    {
        std::string s;
        std::cin >> s;
        if (s.empty())
            continue;
        map.emplace_back(std::move(s));
    }

    std::cout << part1(map) << '\n';
    std::cout << part2(map) << '\n';

    return 0;
}
