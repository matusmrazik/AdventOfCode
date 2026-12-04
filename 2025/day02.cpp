#include <cstdint>
#include <iostream>
#include <vector>

constexpr int count_digits(std::int64_t num)
{
    if (num == 0)
        return 1;
    int result{0};
    while (num > 0)
    {
        ++result;
        num /= 10;
    }
    return result;
}

constexpr std::int64_t pow10(int n)
{
    if (n == 0)
        return 1;
    return 10 * pow10(n - 1);
}

auto part1(const std::vector<std::pair<std::int64_t, std::int64_t>> &ranges)
{
    std::int64_t result{0};
    for (const auto &range : ranges)
    {
        for (std::int64_t i = range.first; i <= range.second; ++i)
        {
            const int digits = count_digits(i);
            if (digits % 2 != 0)
                continue;
            const std::int64_t mask = pow10(digits / 2);
            if ((i / mask) == (i % mask))
                result += i;
        }
    }

    return result;
}

auto part2(const std::vector<std::pair<std::int64_t, std::int64_t>> &ranges)
{
    std::int64_t result{0};
    for (const auto &range : ranges)
    {
        for (std::int64_t i = range.first; i <= range.second; ++i)
        {
            const int digits = count_digits(i);
            bool ok = true;
            for (int chunk_count = 2; chunk_count <= digits; ++chunk_count)
            {
                if (digits % chunk_count != 0)
                    continue;

                const std::int64_t mask = pow10(digits / chunk_count);
                const std::int64_t chunk = i % mask;

                auto temp = chunk;
                for (int j = 1; j < chunk_count; ++j)
                {
                    temp = temp * mask + chunk;
                }

                if (temp == i)
                {
                    ok = false;
                    break;
                }
            }

            if (!ok)
                result += i;
        }
    }

    return result;
}

int main()
{
    std::ios::sync_with_stdio(false);

    std::vector<std::pair<std::int64_t, std::int64_t>> ranges;
    while (true)
    {
        char sep;
        std::int64_t lhs, rhs;
        std::cin >> lhs >> sep >> rhs;
        if (!std::cin)
            break;
        ranges.emplace_back(lhs, rhs);
        std::cin >> sep; // read comma
        if (!std::cin)
            break;
    }

    std::cout << part1(ranges) << '\n';
    std::cout << part2(ranges) << '\n';

    return 0;
}
