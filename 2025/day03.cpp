#include <algorithm>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

auto find_max_joltage(const std::string &bank, std::size_t batteries)
{
    std::int64_t result{0};
    auto it = bank.begin();
    for (std::size_t i{1}; i <= batteries; ++i)
    {
        it = std::max_element(
            i == 1 ? bank.begin() : std::next(it),
            std::prev(bank.end(), batteries - i)
        );
        result = result * 10 + (*it - '0');
    }
    return result;
}

auto part1(const std::vector<std::string> &banks)
{
    std::int64_t result{0};
    for (const auto &bank : banks)
        result += find_max_joltage(bank, 2);
    return result;
}

auto part2(const std::vector<std::string> &banks)
{
    std::int64_t result{0};
    for (const auto &bank : banks)
        result += find_max_joltage(bank, 12);
    return result;
}

int main()
{
    std::ios::sync_with_stdio(false);

    std::vector<std::string> banks;
    while (true)
    {
        std::string line;
        std::cin >> line;
        if (!std::cin)
            break;
        banks.emplace_back(std::move(line));
    }

    std::cout << part1(banks) << '\n';
    std::cout << part2(banks) << '\n';

    return 0;
}
