#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

enum Tile : char
{
    EMPTY = '.',
    SPLITTER = '^',
    SOURCE = 'S',
};

auto part1(const std::vector<std::string> &diagram)
{
    std::size_t splits{0};
    std::set<std::size_t> beams{diagram.front().find(SOURCE)};
    for (std::size_t i{1}; i < diagram.size(); ++i)
    {
        std::set<std::size_t> new_beams;
        for (const auto &beam_pos : beams)
        {
            if (diagram.at(i).at(beam_pos) != SPLITTER)
            {
                new_beams.insert(beam_pos);
                continue;
            }
            ++splits;
            new_beams.insert({beam_pos - 1, beam_pos + 1});
        }
        beams = std::move(new_beams);
    }
    return splits;
}

auto part2(const std::vector<std::string> &diagram)
{
    std::map<std::size_t, std::size_t> beams;
    beams[diagram.front().find(SOURCE)] = 1;
    for (std::size_t i{1}; i < diagram.size(); ++i)
    {
        std::map<std::size_t, std::size_t> new_beams;
        for (const auto &[beam_pos, beam_weight] : beams)
        {
            if (diagram.at(i).at(beam_pos) != SPLITTER)
            {
                new_beams[beam_pos] += beam_weight;
                continue;
            }
            new_beams[beam_pos - 1] += beam_weight;
            new_beams[beam_pos + 1] += beam_weight;
        }
        beams = std::move(new_beams);
    }

    std::size_t result{0};
    for (const auto &[_, beam_weight] : beams)
        result += beam_weight;
    return result;
}

int main()
{
    std::ios::sync_with_stdio(false);

    std::vector<std::string> diagram;
    while (true)
    {
        std::string line;
        std::cin >> line;
        if (!std::cin)
            break;
        diagram.emplace_back(std::move(line));
    }

    std::cout << part1(diagram) << '\n';
    std::cout << part2(diagram) << '\n';

    return 0;
}
