#include <algorithm>
#include <iostream>
#include <string>
#include <string_view>
#include <unordered_map>

constexpr std::string_view WAYPOINTS{"roygbv"};
constexpr char START_WAYPOINT = 'r';

constexpr std::size_t START_POSITION = std::distance(
    std::cbegin(WAYPOINTS),
    std::find(std::cbegin(WAYPOINTS), std::cend(WAYPOINTS), START_WAYPOINT)
);

auto compute_distances()
{
    constexpr auto distance = [](std::size_t src, std::size_t dst)
    {
        if (dst < src + 1)
            return dst + WAYPOINTS.size() - src;
        return dst - src;
    };

    std::unordered_map<char, std::unordered_map<char, int>> result;
    for (std::size_t i{0}; i < WAYPOINTS.size(); ++i)
    {
        for (std::size_t j{0}; j < WAYPOINTS.size(); ++j)
        {
            result[WAYPOINTS.at(i)][WAYPOINTS.at(j)] = distance(i, j);
        }
    }
    return result;
}

int part1(const std::string &program)
{
    const auto distances = compute_distances();

    int result{distances.at(START_WAYPOINT).at(program.at(0))};
    for (std::size_t i{1}; i < program.size(); ++i)
    {
        result += distances.at(program.at(i - 1)).at(program.at(i));
    }

    return result;
}

int part2(const std::string &program)
{
    const auto distances = compute_distances();

    std::unordered_map<char, int> counts;
    std::ranges::for_each(
        WAYPOINTS, [&](char item)
        { counts[item] = 0; }
    );
    std::ranges::for_each(
        program, [&](char item)
        { ++counts[item]; }
    );

    int result{0};
    std::size_t cur_pos{START_POSITION};
    while (true)
    {
        // find waypoint with max distance from current waypoint
        int max_dist{0};
        std::size_t diff{0};
        for (std::size_t i{0}; i < WAYPOINTS.size(); ++i)
        {
            const std::size_t d{cur_pos < i ? cur_pos + WAYPOINTS.size() - i : cur_pos - i};
            if (counts.at(WAYPOINTS.at(d)) > 0)
            {
                const int dist = distances.at(WAYPOINTS.at(cur_pos)).at(WAYPOINTS.at(d));
                if (dist > max_dist)
                {
                    max_dist = dist;
                    diff = i;
                }
            }
        }

        // if no such waypoint is found, exit
        if (max_dist == 0)
            break;

        // move to the max distance waypoint
        cur_pos = cur_pos < diff ? cur_pos + WAYPOINTS.size() - diff : cur_pos - diff;

        // add distance (moving to the next waypoint) + how long we stay in the same waypoint (that's the count - 1),
        // because staying in the same waypoint is the longest
        result += max_dist + WAYPOINTS.size() * (counts.at(WAYPOINTS.at(cur_pos)) - 1);
        counts[WAYPOINTS.at(cur_pos)] = 0;
    }

    return result;
}

int main()
{
    std::ios::sync_with_stdio(false);

    std::string program;
    std::cin >> program;

    std::cout << part1(program) << '\n';
    std::cout << part2(program) << '\n';

    return 0;
}
