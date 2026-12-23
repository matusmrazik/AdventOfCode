#ifndef __AOC_STRING_HPP__
#define __AOC_STRING_HPP__

#include <string>
#include <string_view>
#include <vector>

/**
 * Split string viewed by `str` using characters in `delim` and return views to the segments.
 *
 * Since the returned views point to the original string, they must not be used after the original
 * string is changed or destroyed.
 */
constexpr std::vector<std::string_view> split_string_as_views(std::string_view str, std::string_view delim = " ")
{
    std::vector<std::string_view> segments;
    const char *p{nullptr};
    std::size_t length{};
    for (std::size_t i{0}; i < str.size(); ++i)
    {
        if (!delim.contains(str[i]))
        {
            if (p == nullptr)
            {
                p = &str[i];
                length = 0;
            }
            ++length;
        }
        else
        {
            if (p != nullptr)
            {
                segments.emplace_back(p, length);
                p = nullptr;
            }
        }
    }
    if (p != nullptr)
        segments.emplace_back(p, length);
    return segments;
}

/**
 * Split string viewed by `str` using characters in `delim` and return copies of the segments.
 */
constexpr std::vector<std::string> split_string(std::string_view str, std::string_view delim = " ")
{
    std::vector<std::string> segments;
    const auto views = split_string_as_views(str, delim);
    for (const auto &view : views)
        segments.emplace_back(view);
    return segments;
}

#endif // __AOC_STRING_HPP__
