#include "point.hpp"

#include <algorithm>
#include <iostream>
#include <set>
#include <vector>

constexpr std::int64_t distance(const Point<3, int> &lhs, const Point<3, int> &rhs)
{
    std::int64_t result{0};
    for (std::size_t i{0}; i < lhs.size(); ++i)
    {
        std::int64_t x = lhs[i] - rhs[i];
        result += x * x;
    }
    return result;
}

auto compute_pair_distances(const std::vector<Point<3, int>> &positions)
{
    std::vector<std::pair<std::int64_t, Point2D<std::size_t>>> distances;
    for (std::size_t i{0}; i < positions.size(); ++i)
        for (std::size_t j{i + 1}; j < positions.size(); ++j)
            distances.emplace_back(distance(positions[i], positions[j]), Point2D{i, j});
    std::ranges::sort(
        distances,
        [](const auto &lhs, const auto &rhs)
        { return lhs.first < rhs.first; }
    );
    return distances;
}

bool process_pair(const Point2D<std::size_t> &pair, std::vector<std::set<std::size_t>> &circuits)
{
    auto it1 = std::ranges::find_if(
        circuits,
        [val = pair[0]](const auto &circuit)
        { return circuit.contains(val); }
    );
    auto it2 = std::ranges::find_if(
        circuits,
        [val = pair[1]](const auto &circuit)
        { return circuit.contains(val); }
    );

    if (it1 == circuits.end())
    {
        if (it2 == circuits.end())
            // if neither one is a part of any circuit, they form a new circuit
            circuits.emplace_back(std::set{pair[0], pair[1]});
        else
            // if only the second one is in a circuit, add the first one to it
            it2->insert(pair[0]);
    }
    else if (it2 == circuits.end())
        // if only the first one is in a circuit, add the second one to it
        it1->insert(pair[1]);
    else if (it1 != it2)
    {
        // if both are parts of different circuits, merge the circuits together
        it1->merge(*it2);
        circuits.erase(it2);
    }
    else
        return false;
    return true;
}

auto part1(const std::vector<Point<3, int>> &positions)
{
    constexpr std::size_t MAX_PAIRS = 1000;
    constexpr std::size_t LARGEST_CIRCUITS = 3;

    const auto distances = compute_pair_distances(positions);

    std::vector<std::set<std::size_t>> circuits;
    std::size_t found_pairs{0};
    for (const auto &[_, pair] : distances)
    {
        if (found_pairs == MAX_PAIRS)
            break;
        ++found_pairs;
        process_pair(pair, circuits);
    }

    std::ranges::sort(
        circuits,
        [](const auto &lhs, const auto &rhs)
        { return lhs.size() > rhs.size(); }
    );

    std::size_t result{1};
    for (std::size_t i{0}; i < LARGEST_CIRCUITS && i < circuits.size(); ++i)
        result *= circuits[i].size();
    return result;
}

auto part2(const std::vector<Point<3, int>> &positions)
{
    const auto distances = compute_pair_distances(positions);

    std::vector<std::set<std::size_t>> circuits;
    std::size_t result{0};
    for (const auto &[_, pair] : distances)
    {
        if (process_pair(pair, circuits))
            result = positions[pair[0]].x() * positions[pair[1]].x();
    }

    return result;
}

int main()
{
    std::ios::sync_with_stdio(false);

    std::vector<Point<3, int>> positions;
    while (true)
    {
        char c;
        int x, y, z;
        std::cin >> x >> c >> y >> c >> z;
        if (!std::cin)
            break;
        positions.emplace_back(x, y, z);
    }

    std::cout << part1(positions) << '\n';
    std::cout << part2(positions) << '\n';

    return 0;
}
