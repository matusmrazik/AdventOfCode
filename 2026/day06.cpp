#include <algorithm>
#include <array>
#include <functional>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

struct Point
{
    int x, y;
};

constexpr Point operator+(const Point &p1, const Point &p2)
{
    return {p1.x + p2.x, p1.y + p2.y};
}

constexpr Point operator-(const Point &p1, const Point &p2)
{
    return {p1.x - p2.x, p1.y - p2.y};
}

constexpr bool operator==(const Point &p1, const Point &p2)
{
    return p1.x == p2.x && p1.y == p2.y;
}

std::ostream &operator<<(std::ostream &os, const Point &p)
{
    return os << p.x << ',' << p.y;
}

constexpr std::array IDS{
    std::make_pair(1, Point{47, 30}),
    std::make_pair(2, Point{29, 59}),
    std::make_pair(3, Point{56, 35}),
};
constexpr auto ID = 2026;

auto part1(const std::map<int, std::set<int>> &graph)
{
    std::set<int> traversed;
    while (true)
    {
        std::set<int> outer_nodes;
        for (const auto &[node, node_neighbors] : graph)
        {
            if (traversed.contains(node))
                continue;
            const auto c = std::ranges::count_if(
                node_neighbors,
                [&](auto &&item)
                { return !traversed.contains(item); });
            if (c < 4)
                outer_nodes.insert(node);
        }
        if (outer_nodes.size() == 1)
            return *outer_nodes.begin();
        for (const auto &x : outer_nodes)
        {
            traversed.insert(x);
        }
        outer_nodes.clear();
    }
}

auto part2(const std::map<int, std::set<int>> &graph)
{
    std::map<int, Point> coords;

    auto node_iter = std::ranges::find_if(
        graph,
        [](auto &&item)
        { return item.second.size() == 2; });
    if (node_iter == std::end(graph))
        throw std::runtime_error{"No corner node found"};
    auto node = node_iter->first;
    std::vector<int> row_nodes{{node}};
    coords[node] = {0, 0};

    while (true)
    {
        std::set<int> n2;
        const auto &v = graph.at(node);
        auto iter = std::ranges::find_if(
            v,
            [&](auto &&item)
            { return graph.at(item).size() == 2 && !coords.contains(item); });
        if (iter != std::end(v))
        {
            node = *iter;
            coords[node] = {static_cast<int>(row_nodes.size()), 0};
            row_nodes.push_back(node);
            break;
        }
        iter = std::ranges::find_if(
            v,
            [&](auto &&item)
            { return graph.at(item).size() == 3 && !coords.contains(item); });
        if (iter != std::end(v))
        {
            node = *iter;
            coords[node] = {static_cast<int>(row_nodes.size()), 0};
            row_nodes.push_back(node);
        }
    }

    int col{0};
    while (true)
    {
        std::vector<int> new_row_nodes;
        ++col;
        for (std::size_t row{0}; row < row_nodes.size(); ++row)
        {
            node = row_nodes.at(row);
            const auto &v = graph.at(node);
            auto iter = std::ranges::find_if(
                v,
                [&](auto &&item)
                { return !coords.contains(item); });
            if (iter == std::end(v))
                break;
            auto neighbor = *iter;
            new_row_nodes.push_back(neighbor);
            coords[neighbor] = {static_cast<int>(row), col};
        }
        if (new_row_nodes.empty())
            break;
        row_nodes = std::move(new_row_nodes);
    }

    const auto N = col;

    using Transformation = std::function<Point(const Point &)>;
    const std::array<Transformation, 8UL> transformations{
        [](const Point &p)
        { return Point{p.x, p.y}; },
        [](const Point &p)
        { return Point{p.y, p.x}; },
        [=](const Point &p)
        { return Point{p.x, N - 1 - p.y}; },
        [=](const Point &p)
        { return Point{p.y, N - 1 - p.x}; },
        [=](const Point &p)
        { return Point{N - 1 - p.x, N - 1 - p.y}; },
        [=](const Point &p)
        { return Point{N - 1 - p.y, N - 1 - p.x}; },
        [=](const Point &p)
        { return Point{N - 1 - p.x, p.y}; },
        [=](const Point &p)
        { return Point{N - 1 - p.y, p.x}; },
    };

    for (const auto &t : transformations)
    {
        Point d{0, 0};
        bool set = false, ok = true;
        for (const auto &[id, c] : IDS)
        {
            auto p1 = t(coords.at(id));
            if (!set)
            {
                d = c - p1;
                set = true;
                continue;
            }
            if (c - p1 != d)
            {
                ok = false;
                break;
            }
        }
        if (ok)
        {
            return t(coords.at(ID)) + d;
        }
    }

    throw std::runtime_error{"No solution found"};
}

int main()
{
    std::ios::sync_with_stdio(false);

    std::map<int, std::set<int>> graph;
    while (true)
    {
        std::stringstream ss;
        std::string s;
        std::cin >> s;
        if (!std::cin)
            break;
        ss << s;
        char sep;
        int src, dst;
        ss >> src;
        while (true)
        {
            ss >> sep >> dst;
            if (!ss)
                break;
            graph[src].insert(dst);
            graph[dst].insert(src);
        }
    }

    std::cout << part1(graph) << '\n';
    std::cout << part2(graph) << '\n';

    return 0;
}
