#include <iostream>
#include <string>
#include <utility>
#include <vector>

int compute_instructions(const std::string &code)
{
    for (std::size_t dl{1}; dl < code.size(); ++dl)
    {
        bool dl_ok = true;
        for (std::size_t pos{0}; pos < dl; ++pos)
        {
            char c = '?';
            for (std::size_t i{pos}; i < code.size(); i += dl)
            {
                if (code.at(i) == '?')
                    continue;
                if (c == '?')
                {
                    c = code.at(i);
                    continue;
                }
                if (code.at(i) != c)
                {
                    dl_ok = false;
                    break;
                }
            }
            if (!dl_ok)
                break;
        }
        if (dl_ok)
            return dl;
    }
    return code.size();
}

std::string join_codes(const std::vector<std::string> &codes)
{
    std::string result;

    std::size_t size{0};
    for (const auto &code : codes)
    {
        size += code.size();
    }
    result.reserve(size);

    for (const auto &code : codes)
    {
        result.append(code);
    }

    return result;
}

int part1(const std::vector<std::string> &codes)
{
    int result{0};
    for (const auto &code : codes)
    {
        result += compute_instructions(code);
    }
    return result;
}

int part2(const std::vector<std::string> &codes)
{
    const auto code = join_codes(codes);
    return compute_instructions(code);
}

int main()
{
    std::ios::sync_with_stdio(false);

    std::vector<std::string> codes;
    while (true)
    {
        std::string s;
        std::cin >> s;
        if (!std::cin)
            break;
        codes.emplace_back(std::move(s));
    }

    std::cout << part1(codes) << '\n';
    std::cout << part2(codes) << '\n';

    return 0;
}
