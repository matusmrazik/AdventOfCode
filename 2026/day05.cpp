#include <algorithm>
#include <iostream>
#include <numeric>
#include <optional>
#include <queue>
#include <set>
#include <string>
#include <string_view>
#include <vector>

std::string_view subview(const std::string &s, std::size_t pos, std::size_t len = std::string::npos)
{
    return std::string_view{s.data() + pos, std::min(len, s.size() - pos)};
}

int parse_int(std::string_view sv)
{
    int result{0};
    for (auto it = sv.crbegin(); it != sv.crend(); ++it)
    {
        const auto c = *it;
        if (c < '0' || c > '9')
            throw std::runtime_error{"Non numeric character found"};
        result = result * 10 + (c - '0');
    }
    return result;
}

struct Button
{
    explicit Button(const std::string &text)
    {
        if (text == "[bksp]")
        {
            this->action = DEL;
        }
        else if (text == "[oct]")
        {
            this->action = OCT;
        }
        else if (text.at(1) == '*')
        {
            this->action = MUL;
            this->op1 = parse_int(subview(text, 2, text.size() - 3));
        }
        else if (text.at(1) == '/')
        {
            this->action = DIV;
            this->op1 = parse_int(subview(text, 2, text.size() - 3));
        }
        else
        {
            const auto pos = text.find("->");
            if (pos == std::string::npos)
            {
                this->action = ADD;
                this->op1 = parse_int(subview(text, 1, text.size() - 2));
            }
            else
            {
                this->action = REP;
                this->op1 = parse_int(subview(text, 1, pos - 1));
                this->op2 = parse_int(subview(text, pos + 2, text.size() - pos - 3));
            }
        }
    }

    enum ButtonOperation
    {
        ADD,
        DEL,
        MUL,
        DIV,
        OCT,
        REP,
    } action;

    int op1, op2;
};

constexpr int replace_digit(int value, int digit, int new_digit)
{
    if (digit < 0 || digit > 9)
        throw std::runtime_error{"Not a digit"};
    if (new_digit < 0 || new_digit > 9)
        throw std::runtime_error{"Not a digit"};

    if (value == digit)
        return new_digit;

    int result{0}, d{1};
    while (value > 0)
    {
        const int last_digit = value % 10;
        result += (last_digit == digit ? new_digit : last_digit) * d;
        d *= 10;
        value /= 10;
    }
    return result;
}

constexpr int to_oct(int value)
{
    int result{0}, d{1};
    while (value > 0)
    {
        const int last_digit = value & 0b111;
        result += last_digit * d;
        d *= 10;
        value >>= 3;
    }
    return result;
}

int press_button(int value, const Button &button, std::optional<int> max_value = std::nullopt)
{
    int new_value{};
    switch (button.action)
    {
        case Button::ADD:
            new_value = value * 10 + button.op1;
            break;
        case Button::DEL:
            new_value = value / 10;
            break;
        case Button::MUL:
            new_value = value * button.op1;
            break;
        case Button::DIV:
            new_value = value / button.op1;
            break;
        case Button::OCT:
            new_value = to_oct(value);
            break;
        case Button::REP:
            new_value = replace_digit(value, button.op1, button.op2);
            break;
    }
    if (!max_value.has_value() || new_value < *max_value)
        return new_value;
    return value;
}

int part1(const std::vector<Button> &buttons)
{
    constexpr int MAX_BUTTONS = 3;
    std::set<int> s;
    std::queue<std::pair<int, int>> q{{std::make_pair(0, 0)}}; // current value, number of buttons pressed
    while (!q.empty())
    {
        const auto item = q.front();
        q.pop();
        s.insert(item.first);
        if (item.second == MAX_BUTTONS)
            continue;
        for (const auto &btn : buttons)
        {
            q.push(std::make_pair(press_button(item.first, btn), item.second + 1));
        }
    }
    return std::accumulate(s.begin(), s.end(), 0);
}

int part2(const std::vector<Button> &buttons)
{
    constexpr int MAX_VALUE = 10000;
    std::set<int> s;
    std::queue<int> q{{0}}; // current value
    while (!q.empty())
    {
        const auto item = q.front();
        q.pop();
        if (s.contains(item))
            continue;
        s.insert(item);
        for (const auto &btn : buttons)
        {
            q.push(press_button(item, btn, MAX_VALUE));
        }
    }
    return std::accumulate(s.begin(), s.end(), 0);
}

int main()
{
    std::ios::sync_with_stdio(false);

    std::vector<Button> buttons;
    while (true)
    {
        std::string s;
        std::cin >> s;
        if (!std::cin)
            break;
        buttons.emplace_back(s);
    }

    std::cout << part1(buttons) << '\n';
    std::cout << part2(buttons) << '\n';

    return 0;
}
