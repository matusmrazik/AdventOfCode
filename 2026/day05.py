import sys
import itertools
import collections


class Button:
    def __init__(self, text: str):
        trimmed = text[1:-1]
        if trimmed == 'bksp':
            self.action = 'DEL'
            self.value = None
        elif trimmed == 'oct':
            self.action = 'OCT'
            self.value = None
        elif trimmed[0] == '*':
            self.action = 'MUL'
            self.value = int(trimmed[1:])
        elif trimmed[0] == '/':
            self.action = 'DIV'
            self.value = int(trimmed[1:])
        elif '->' in trimmed:
            self.action = 'REP'
            self.value = tuple(int(_) for _ in trimmed.split('->'))
        else:
            self.action = 'ADD'
            self.value = int(trimmed)

    def __repr__(self):
        return f'Button[{self.action}, {self.value}]'


def press_button(value: int, button: Button, max_value: int | None = None):
    new_value = 0
    match button.action:
        case 'ADD':
            new_value = value * 10 + button.value
        case 'DEL':
            new_value = value // 10
        case 'MUL':
            new_value = value * button.value
        case 'DIV':
            new_value = value // button.value
        case 'REP':
            new_value = int(str(value).replace(
                str(button.value[0]), str(button.value[1])))
        case 'OCT':
            new_value = int(oct(value)[2:])
    if max_value is None or new_value < max_value:
        return new_value
    return value


def part1(buttons: list[Button]):
    s = set()
    for num in range(1, 4):
        for comb in itertools.product(range(len(buttons)), repeat=num):
            value = 0
            for i in comb:
                value = press_button(value, buttons[i])
            s.add(value)
    return sum(s)


def part2(buttons: list[Button]):
    s = set()
    q = collections.deque([0])
    max_value = 10 ** 4
    while len(q) > 0:
        item = q.popleft()
        if item in s:
            continue
        s.add(item)
        for btn in buttons:
            q.append(press_button(item, btn, max_value))
    return sum(s)


def run():
    arg = sys.stdin.readline()

    buttons = [Button(x) for x in arg.strip().split(' ')]

    print(part1(buttons))
    print(part2(buttons))


if __name__ == '__main__':
    run()
