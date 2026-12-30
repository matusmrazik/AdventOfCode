#include "matrix.hpp"
#include "point.hpp"
#include "vector.hpp"

#include <iostream>
#include <queue>
#include <set>
#include <string>
#include <vector>

enum Tile : char
{
    PATH = '.',
    CRYSTAL = '#',
    ROBOT = '@',
    SHELTER = 'S',
};

constexpr Point2D<int> DIRECTIONS[]{
    {-1, 0}, {1, 0}, {0, -1}, {0, 1}
};

auto find_map_distances(const std::vector<std::string> &map)
{
    auto result = std::make_tuple(
        std::vector<Point2D<std::size_t>>{},          // robot positions
        std::vector<Point2D<std::size_t>>{},          // shelter positions
        Matrix2D<int>{map.size(), map.front().size()} // distance matrix
    );
    auto &[robots, shelters, distances] = result;

    distances.for_each(
        [&](auto &&item, std::size_t row, std::size_t col)
        {
            switch (map[row].at(col))
            {
                case CRYSTAL:
                    item = -1;
                    break;
                case PATH:
                    item = std::numeric_limits<decltype(distances)::value_type>::max();
                    break;
                case ROBOT:
                    item = std::numeric_limits<decltype(distances)::value_type>::max();
                    robots.emplace_back(row, col);
                    break;
                case SHELTER:
                    item = 0;
                    shelters.emplace_back(row, col);
                    break;
                default:
                    throw std::runtime_error{"Unknown character"};
            }
        }
    );

    std::queue<Point2D<std::size_t>> q{shelters.cbegin(), shelters.cend()};
    while (!q.empty())
    {
        const auto p = q.front();
        q.pop();

        for (const auto &dir : DIRECTIONS)
        {
            const auto next = p + dir;
            if (next.x() >= distances.rows() || next.y() >= distances.cols())
                continue;
            if (distances[next] < 0)
                continue;
            if (distances[p] + 1 < distances[next])
            {
                distances[next] = distances[p] + 1;
                q.push(next);
            }
        }
    }

    return result;
}

auto solve_map(const std::vector<std::string> &map)
{
    const auto [robots, _, distances] = find_map_distances(map);

    std::int64_t result{0};
    for (const auto &robot : robots)
        result += distances[robot];

    return result;
}

struct VectorComp
{
    template <numeric T>
    constexpr bool operator()(const Vector<T> &lhs, const Vector<T> &rhs) const
    {
        for (std::size_t i{0}; i < lhs.size() && i < rhs.size(); ++i)
        {
            if (lhs[i] < rhs[i])
                return true;
            if (rhs[i] < lhs[i])
                return false;
        }
        return lhs.size() < rhs.size();
    }
};

struct VisitData
{
    Vector<std::uint16_t> coords;
    int max_robot_distance;
    int move_count;

    // determines priority in a priority queue - lower means lower priority
    constexpr bool operator<(const VisitData &other) const
    {
        return move_count + max_robot_distance > other.move_count + other.max_robot_distance;
    }
};

auto solve_map_broadcast_mode(const std::vector<std::string> &map)
{
    const auto [robots, shelters, distances] = find_map_distances(map);

    std::set<Vector<std::uint16_t>, VectorComp> visited;
    std::priority_queue<VisitData> pq;
    {
        VisitData data{.coords{robots.size() * 2}, .max_robot_distance{0}, .move_count{0}};
        for (std::size_t i{0}; const auto &robot : robots)
        {
            data.coords[i++] = static_cast<std::uint16_t>(robot.x());
            data.coords[i++] = static_cast<std::uint16_t>(robot.y());
            data.max_robot_distance = std::max(data.max_robot_distance, distances[robot]);
        }
        pq.push(std::move(data));
    }

    Vector<std::uint16_t> shelter_coords(shelters.size() * 2);
    for (std::size_t i{0}; const auto &shelter : shelters)
    {
        shelter_coords[i++] = static_cast<std::uint16_t>(shelter.x());
        shelter_coords[i++] = static_cast<std::uint16_t>(shelter.y());
    }

    while (!pq.empty())
    {
        const auto item = pq.top();
        pq.pop();

        if (visited.contains(item.coords))
            continue;

        visited.insert(item.coords);

        for (const auto &dir : DIRECTIONS)
        {
            bool is_final = true;
            VisitData next{.coords{item.coords}, .max_robot_distance{0}, .move_count{item.move_count + 1}};
            for (std::size_t i{0}; i < item.coords.size(); i += 2)
            {
                Point2D p{item.coords[i], item.coords[i + 1]};
                p += dir;
                if (p.x() >= distances.rows() || p.y() >= distances.cols() || distances[p] == -1)
                {
                    if (is_final && map[item.coords[i]][item.coords[i + 1]] != SHELTER)
                        is_final = false;
                    next.max_robot_distance = std::max(next.max_robot_distance, distances[item.coords[i], item.coords[i + 1]]);
                    continue;
                }
                next.coords[i] = p.x();
                next.coords[i + 1] = p.y();
                if (is_final && map[p.x()][p.y()] != SHELTER)
                    is_final = false;
                next.max_robot_distance = std::max(next.max_robot_distance, distances[p]);
            }

            if (is_final)
                return static_cast<std::int64_t>(next.move_count);

            pq.push(std::move(next));
        }
    }

    return static_cast<std::int64_t>(0);
}

auto part1(const std::vector<std::vector<std::string>> &maps)
{
    std::int64_t result{1};
    for (const auto &map : maps)
        result *= solve_map(map);
    return result;
}

auto part2(const std::vector<std::vector<std::string>> &maps)
{
    std::int64_t result{1};
    for (const auto &map : maps)
        result *= solve_map_broadcast_mode(map);
    return result;
}

int main()
{
    std::ios::sync_with_stdio(false);

    std::vector<std::vector<std::string>> maps;
    std::size_t last_line_len{0};
    while (true)
    {
        std::string line;
        std::getline(std::cin, line);
        if (!std::cin)
            break;
        if (line.empty())
        {
            last_line_len = 0;
            continue;
        }
        if (last_line_len == 0)
            maps.emplace_back();
        last_line_len = line.size();
        maps.back().emplace_back(std::move(line));
    }

    std::cout << part1(maps) << '\n';
    std::cout << part2(maps) << '\n';

    return 0;
}
