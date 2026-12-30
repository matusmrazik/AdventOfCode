#include "matrix.hpp"
#include "point.hpp"
#include "point_print.hpp"

#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

struct Instruction
{
    enum Type
    {
        EXACT,
        DIFF,
        BETWEEN,
    } type;

    std::string node, param1, param2;
    Point2D<double> point;
};

void solve_equation_system(Matrix2D<double> &matrix, std::size_t sol_dims = 1)
{
    for (std::size_t r{0}, c{0}; r < matrix.rows() && c + sol_dims < matrix.cols();)
    {
        // find pivot for this column
        if (matrix.at(r, c) == 0)
        {
            std::size_t i{r + 1};
            while (i < matrix.rows())
            {
                if (matrix.at(i, c) != 0)
                    break;
                ++i;
            }
            // if pivot not found, go to next column
            if (i == matrix.rows())
            {
                ++c;
                continue;
            }
            for (std::size_t j{0}; j < matrix.cols(); ++j)
            {
                matrix.at(r, j) = std::exchange(matrix.at(i, j), matrix.at(r, j));
            }
        }

        // normalize row
        const auto t = matrix.at(r, c);
        for (std::size_t j{0}; j < matrix.cols(); ++j)
        {
            matrix.at(r, j) /= t;
        }

        // clear column in every other row by subtracting a multiple of this row
        for (std::size_t i{0}; i < matrix.rows(); ++i)
        {
            if (i == r)
                continue;
            const auto t = matrix.at(i, c);
            if (t != 0)
            {
                for (std::size_t j{0}; j < matrix.cols(); ++j)
                {
                    matrix.at(i, j) -= t * matrix.at(r, j);
                }
            }
        }

        ++r;
        ++c;
    }
}

auto build_map(const std::vector<Instruction> &instructions)
{
    std::map<std::string, std::size_t> node_indices;

    const auto assign_node_index = [&](const std::string &node)
    {
        if (node_indices.contains(node))
            return;
        node_indices[node] = node_indices.size();
    };

    for (const auto &instr : instructions)
    {
        assign_node_index(instr.node);
        switch (instr.type)
        {
            case Instruction::DIFF:
                assign_node_index(instr.param1);
                break;
            case Instruction::BETWEEN:
                assign_node_index(instr.param1);
                assign_node_index(instr.param2);
                break;
            default:
                break;
        }
    }

    std::vector<std::string> node_names{node_indices.size()};
    for (const auto &[node_name, node_index] : node_indices)
    {
        node_names.at(node_index) = node_name;
    }

    Matrix2D<double> matrix{instructions.size(), node_indices.size() + 2};
    for (std::size_t i{0}; i < instructions.size(); ++i)
    {
        const auto &instr = instructions[i];
        switch (instr.type)
        {
            case Instruction::EXACT:
                // a = x
                matrix[i, node_indices.at(instr.node)] = 1;
                matrix[i, matrix.cols() - 2] = instr.point.x();
                matrix[i, matrix.cols() - 1] = instr.point.y();
                break;
            case Instruction::DIFF:
                // a = b + x => a - b = x
                matrix[i, node_indices.at(instr.node)] = 1;
                matrix[i, node_indices.at(instr.param1)] = -1;
                matrix[i, matrix.cols() - 2] = instr.point.x();
                matrix[i, matrix.cols() - 1] = instr.point.y();
                break;
            case Instruction::BETWEEN:
                // a = (b + c) / 2 => 2a - b - c = 0
                matrix[i, node_indices.at(instr.node)] = 2;
                matrix[i, node_indices.at(instr.param1)] = -1;
                matrix[i, node_indices.at(instr.param2)] = -1;
                break;
            default:
                break;
        }
    }

    solve_equation_system(matrix, 2);

    std::map<std::string, Point2D<double>> m;
    for (std::size_t r{0}, c{0}; r < matrix.rows() && c + 2 < matrix.cols();)
    {
        if (matrix.at(r, c) == 0)
        {
            ++c;
            continue;
        }

        bool solved = true;
        for (std::size_t j{c + 1}; j + 2 < matrix.cols(); ++j)
        {
            if (matrix.at(r, j) != 0)
            {
                solved = false;
                break;
            }
        }

        if (solved)
            m[node_names.at(c)] = {matrix.at(r, matrix.cols() - 2), matrix.at(r, matrix.cols() - 1)};

        ++r;
        ++c;
    }

    return m;
}

auto part1(const std::vector<Instruction> &instructions)
{
    const auto m = build_map(instructions);
    return m.at("SHOVEL");
}

auto part2(const std::vector<Instruction> &instructions)
{
    const auto m = build_map(instructions);
    return m.at("X");
}

int main()
{
    std::ios::sync_with_stdio(false);

    std::vector<Instruction> instructions;
    while (true)
    {
        std::string name, s, p1, p2;
        int n1, n2;
        char sep;
        std::cin >> name >> s;
        if (!std::cin)
            break;
        std::cin >> s;
        if (s == "at")
        {
            std::cin >> n1 >> sep >> n2;
            instructions.emplace_back(Instruction{.type = Instruction::EXACT, .node = name, .param1 = "", .param2 = "", .point = Point2D{n1, n2}});
        }
        else if (s == "between")
        {
            std::cin >> p1 >> s >> p2;
            instructions.emplace_back(Instruction{.type = Instruction::BETWEEN, .node = name, .param1 = p1, .param2 = p2, .point = Point2D{0, 0}});
        }
        else
        {
            std::stringstream ss;
            ss << s;
            ss >> n1 >> sep >> n2;
            std::cin >> s >> p1;
            instructions.emplace_back(Instruction{.type = Instruction::DIFF, .node = name, .param1 = p1, .param2 = "", .point = Point2D{n1, n2}});
        }
    }

    std::cout << part1(instructions) << '\n';
    std::cout << part2(instructions) << '\n';

    return 0;
}
