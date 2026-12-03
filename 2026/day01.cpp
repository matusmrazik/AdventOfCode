#include <algorithm>
#include <concepts>
#include <iostream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

template <std::predicate<int, int> Comparator = std::less<int>>
std::vector<int> sort_ids(const std::vector<int> &ids, Comparator comp)
{
    std::vector<int> result;
    std::unordered_map<int, int> counts;
    for (const auto &item : ids)
    {
        if (!counts.contains(item))
            result.push_back(item);
        ++counts[item];
    }

    const auto sorter = [comp = comp, &counts = std::as_const(counts)](int lhs, int rhs)
    { return comp(counts.at(lhs), counts.at(rhs)); };

    std::stable_sort(std::begin(result), std::end(result), sorter);
    return result;
}

int part1(const std::vector<int> &ids)
{
    const auto sorted = sort_ids(ids, std::greater<int>{});
    return sorted.at(0) * sorted.at(1) * sorted.at(2);
}

int part2(const std::vector<int> &ids)
{
    const auto sorted = sort_ids(ids, std::less<int>{});
    return sorted.at(0) * sorted.at(1) * sorted.at(2);
}

int main()
{
    std::ios::sync_with_stdio(false);

    std::vector<int> ids;
    while (true)
    {
        int n;
        std::cin >> n;
        if (!std::cin)
            break;
        ids.push_back(n);
    }

    std::cout << part1(ids) << '\n';
    std::cout << part2(ids) << '\n';

    return 0;
}
