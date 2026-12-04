#include <iostream>
#include <vector>

constexpr int COUNT_POSITIONS = 100;
constexpr int START_POSITION = 50;

int part1(const std::vector<std::pair<char, int>> &instructions)
{
    int result{0}, pos{START_POSITION};
    for (const auto &instr : instructions)
    {
        if (instr.first == 'R')
            pos += (instr.second % COUNT_POSITIONS);
        else
            pos -= (instr.second % COUNT_POSITIONS);
        while (pos < 0)
            pos += COUNT_POSITIONS;
        if (pos >= COUNT_POSITIONS)
            pos = pos % COUNT_POSITIONS;
        if (pos == 0)
            ++result;
    }

    return result;
}

int part2(const std::vector<std::pair<char, int>> &instructions)
{
    int result{0}, pos{START_POSITION};
    for (const auto &instr : instructions)
    {
        if (instr.first == 'R')
        {
            int r = COUNT_POSITIONS - pos;
            if (r > instr.second)
            {
                pos += instr.second;
                continue;
            }
            int new_pos_abs = instr.second - r;
            result += 1 + (new_pos_abs / COUNT_POSITIONS);
            pos = new_pos_abs % COUNT_POSITIONS;
        }
        else
        {
            int r = pos == 0 ? COUNT_POSITIONS : pos;
            if (r > instr.second)
            {
                pos -= instr.second;
                if (pos < 0)
                    pos += COUNT_POSITIONS;
                continue;
            }
            int new_pos_abs = instr.second - r;
            result += 1 + (new_pos_abs / COUNT_POSITIONS);
            pos = new_pos_abs % COUNT_POSITIONS == 0 ? 0 : COUNT_POSITIONS - (new_pos_abs % COUNT_POSITIONS);
        }
    }

    return result;
}

int main()
{
    std::ios::sync_with_stdio(false);

    std::vector<std::pair<char, int>> instructions;
    while (true)
    {
        char c;
        int n;
        std::cin >> c >> n;
        if (!std::cin)
            break;
        instructions.emplace_back(c, n);
    }

    std::cout << part1(instructions) << '\n';
    std::cout << part2(instructions) << '\n';

    return 0;
}
