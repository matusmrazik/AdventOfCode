#include "matrix.hpp"
#include "point.hpp"

#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

using Value = std::uint_fast16_t;

// tile character values
constexpr char OBSTRUCTION_C = '#';
constexpr char DAMAGED_C = '.';
constexpr char UP_DOWN_C = '|';
constexpr char LEFT_RIGHT_C = '-';
constexpr char DOWN_RIGHT_C = 'F';
constexpr char DOWN_LEFT_C = '7';
constexpr char UP_RIGHT_C = 'L';
constexpr char UP_LEFT_C = 'J';

// directions
constexpr Value UP = 1;
constexpr Value RIGHT = 2;
constexpr Value DOWN = 4;
constexpr Value LEFT = 8;

// tile values
constexpr Value OBSTRUCTION = 0;
constexpr Value DAMAGED = UP | DOWN | LEFT | RIGHT;
constexpr Value UP_DOWN = UP | DOWN;
constexpr Value LEFT_RIGHT = LEFT | RIGHT;
constexpr Value DOWN_RIGHT = DOWN | RIGHT;
constexpr Value DOWN_LEFT = DOWN | LEFT;
constexpr Value UP_RIGHT = UP | RIGHT;
constexpr Value UP_LEFT = UP | LEFT;

// char to number representation
const std::map<char, Value> CHAR_VALUE_MAP{
    {OBSTRUCTION_C, OBSTRUCTION},
    {DAMAGED_C, DAMAGED},
    {UP_DOWN_C, UP_DOWN},
    {LEFT_RIGHT_C, LEFT_RIGHT},
    {DOWN_RIGHT_C, DOWN_RIGHT},
    {DOWN_LEFT_C, DOWN_LEFT},
    {UP_RIGHT_C, UP_RIGHT},
    {UP_LEFT_C, UP_LEFT},
};

// print times
const std::map<Value, std::size_t> PRINT_TIME_MAP{
    {OBSTRUCTION, 0},
    {DAMAGED, 0},
    {UP_DOWN, 2},
    {LEFT_RIGHT, 3},
    {DOWN_RIGHT, 5},
    {DOWN_LEFT, 7},
    {UP_RIGHT, 11},
    {UP_LEFT, 13},
};

// opposite directions
const std::map<Value, Value> OPPOSITE_DIR_MAP{
    {UP, DOWN},
    {DOWN, UP},
    {LEFT, RIGHT},
    {RIGHT, LEFT},
};

// direction vectors
const std::map<Value, Point2D<int>> DIR_VECTOR_MAP{
    {UP, {-1, 0}},
    {DOWN, {1, 0}},
    {LEFT, {0, -1}},
    {RIGHT, {0, 1}},
};

auto board_to_matrix(const std::vector<std::string> &board)
{
    Matrix2D<Value> result{board.size(), board.front().size()};
    for (std::size_t i{0}; i < board.size(); ++i)
    {
        for (std::size_t j{0}; j < board[i].size(); ++j)
        {
            result.at(i, j) = CHAR_VALUE_MAP.at(board[i][j]);
        }
    }
    return result;
}

auto check_tile(const Matrix2D<Value> &board, const Point2D<std::size_t> &pos)
{
    // forced exits, all exits
    std::pair<Value, Value> result{0, 0};
    for (const auto dir : {UP, DOWN, LEFT, RIGHT})
    {
        const auto npos = pos + DIR_VECTOR_MAP.at(dir);
        if (npos.x() >= board.rows() || npos.y() >= board.cols())
            continue;
        if (board[npos] & OPPOSITE_DIR_MAP.at(dir))
        {
            result.second |= dir;
            if (board[npos] != DAMAGED)
                result.first |= dir;
        }
    }
    return result;
}

void find_traces(Matrix2D<Value> &board)
{
    while (true)
    {
        std::size_t found{0};
        for (std::size_t row{0}; row < board.rows(); ++row)
        {
            for (std::size_t col{0}; col < board.cols(); ++col)
            {
                if (board[row, col] != DAMAGED)
                    continue;

                auto [x_forced, x_all] = check_tile(board, {row, col});
                if (std::popcount(x_forced) == 2)
                {
                    board[row, col] = x_forced;
                    ++found;
                }
                else if (std::popcount(x_all) == 2)
                {
                    board[row, col] = x_all;
                    ++found;
                }
            }
        }
        if (found == 0)
            break;
    }
}

bool solve_board(Matrix2D<Value> &board)
{
    while (true)
    {
        std::size_t found{0};
        for (std::size_t row{0}; row < board.rows(); ++row)
        {
            for (std::size_t col{0}; col < board.cols(); ++col)
            {
                if (board[row, col] != DAMAGED)
                    continue;

                auto [x_forced, x_all] = check_tile(board, {row, col});
                const auto forced_exits = std::popcount(x_forced);
                const auto all_exits = std::popcount(x_all);
                if (forced_exits == 2)
                {
                    board[row, col] = x_forced;
                    ++found;
                    continue;
                }
                if (all_exits == 2)
                {
                    board[row, col] = x_all;
                    ++found;
                    continue;
                }

                if (forced_exits != 1)
                    continue;

                // check all traces for [row, col]
                // if the trace would force the adjacent cell to close a circuit,
                // and there would be still damaged tiles on the board,
                // that trace cannot be there. If only all traces except one are
                // eliminated, the one left must be in position [row, col]
                Value value = 0;
                bool value_found = false;
                for (const auto dir : {UP, DOWN, LEFT, RIGHT})
                {
                    // find exit direction other than forced
                    if ((dir & x_forced) || !(dir & x_all))
                        continue;

                    board[row, col] = x_forced | dir;
                    auto point = Point2D{row, col} + DIR_VECTOR_MAP.at(dir);
                    auto came_from = OPPOSITE_DIR_MAP.at(dir);
                    bool cycle_found = false;
                    while (true)
                    {
                        if (point.x() == row && point.y() == col)
                        {
                            cycle_found = true;
                            break;
                        }
                        auto exits = board[point];
                        if (exits == DAMAGED)
                            exits = check_tile(board, point).first;
                        if (std::popcount(exits) != 2)
                            break;
                        const auto next_dir = exits & ~came_from;
                        point += DIR_VECTOR_MAP.at(next_dir);
                        came_from = OPPOSITE_DIR_MAP.at(next_dir);
                    }
                    board[row, col] = DAMAGED;

                    if (cycle_found)
                        continue;

                    if (value == 0)
                    {
                        value = x_forced | dir;
                        value_found = true;
                    }
                    else
                    {
                        value_found = false;
                        break;
                    }
                }

                if (value_found)
                {
                    board[row, col] = value;
                    ++found;
                }
            }
        }
        if (found == 0)
            break;
    }

    return board.count(DAMAGED) == 0;
}

auto compute_print_time(const Matrix2D<Value> &board)
{
    std::size_t result{0};
    for (std::size_t i{0}; i < board.rows(); ++i)
    {
        for (std::size_t j{0}; j < board.cols(); ++j)
        {
            const auto factor = 1 + i + j * 1000;
            result += factor * PRINT_TIME_MAP.at(board[i, j]);
        }
    }
    return result;
}

auto part1(const std::vector<std::string> &board)
{
    auto sol = board_to_matrix(board);
    find_traces(sol);
    return compute_print_time(sol);
}

auto part2(const std::vector<std::string> &board)
{
    auto sol = board_to_matrix(board);
    find_traces(sol);
    bool solved = solve_board(sol);
    return solved ? compute_print_time(sol) : 0;
}

int main()
{
    std::ios::sync_with_stdio(false);

    std::vector<std::string> board;
    while (true)
    {
        std::string line;
        std::cin >> line;
        if (!std::cin)
            break;
        board.emplace_back(std::move(line));
    }

    std::cout << part1(board) << '\n';
    std::cout << part2(board) << '\n';

    return 0;
}
