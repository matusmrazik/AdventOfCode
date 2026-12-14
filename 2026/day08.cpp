#include <iostream>
#include <string>
#include <vector>

auto part1(const std::string &seed, std::size_t start, std::size_t length)
{
    const auto min_length = start + length - 1;
    std::string str = seed;
    for (std::size_t step{1}; str.size() < min_length; ++step)
    {
        for (std::size_t i{step + step - 1}; i >= step; --i)
        {
            str.push_back(str.at(i - 1));
        }
    }

    return str.substr(start - 1, length);
}

auto part2(const std::string &seed, std::size_t start, std::size_t length)
{
    constexpr std::size_t DELTA = 100'000'000'000'000UL;
    const auto min_length = DELTA + start + length - 1;

    std::size_t pass_len{seed.size()}, step{1};
    while (true)
    {
        pass_len += step;
        if (pass_len >= min_length)
            break;
        ++step;
    }

    std::vector<std::size_t> positions;
    for (std::size_t i{0}; i < length; ++i)
    {
        positions.push_back(DELTA + start + i);
    }

    while (step > 0)
    {
        const auto next_pass_len = pass_len - step;
        for (auto &x : positions)
        {
            if (x <= seed.size())
                continue;
            if (x > next_pass_len)
                x = step + pass_len - x;
        }
        pass_len -= step;
        --step;
    }

    std::string result;
    for (const auto &pos : positions)
    {
        result.push_back(seed.at(pos - 1));
    }

    return result;
}

int main()
{
    std::ios::sync_with_stdio(false);

    std::string seed, s;
    std::size_t length, start;
    std::cin >> s >> seed;
    std::cin >> s >> s >> start;
    std::cin >> s >> s >> length;

    std::cout << part1(seed, start, length) << '\n';
    std::cout << part2(seed, start, length) << '\n';

    return 0;
}
