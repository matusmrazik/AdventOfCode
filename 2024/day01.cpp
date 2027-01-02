#include <algorithm>
#include <iostream>
#include <unordered_map>
#include <vector>

auto part1(const std::vector<std::int64_t> &left, const std::vector<std::int64_t> &right)
{
    auto left_ = left;
    auto right_ = right;
    std::ranges::sort(left_);
    std::ranges::sort(right_);

    std::int64_t result{0};
    for (std::size_t i{0}; i < left_.size(); ++i)
    {
        auto diff = left_[i] > right_[i] ? left_[i] - right_[i] : right_[i] - left_[i];
        result += diff;
    }
    return result;
}

auto part2(const std::vector<std::int64_t> &left, const std::vector<std::int64_t> &right)
{
    std::unordered_map<std::int64_t, std::int64_t> counts;
    for (const auto &value : right)
        ++counts[value];

    std::int64_t result{0};
    for (const auto &value : left)
    {
        auto it = counts.find(value);
        if (it == counts.end())
            continue;
        result += value * it->second;
    }
    return result;
}

int main()
{
    std::ios::sync_with_stdio(false);

    std::vector<std::int64_t> left, right;
    while (true)
    {
        std::int64_t l, r;
        std::cin >> l >> r;
        if (!std::cin)
            break;
        left.push_back(l);
        right.push_back(r);
    }

    std::cout << part1(left, right) << '\n';
    std::cout << part2(left, right) << '\n';

    return 0;
}
