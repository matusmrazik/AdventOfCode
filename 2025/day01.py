import sys

COUNT_POSITIONS = 100
START_POSITION = 50


def part1(instructions: list[tuple[str, int]]):
    result = 0
    pos = START_POSITION

    for instr in instructions:
        if instr[0] == 'R':
            pos += instr[1] % COUNT_POSITIONS
        else:
            pos -= instr[1] % COUNT_POSITIONS
        while pos < 0:
            pos += COUNT_POSITIONS
        if pos >= COUNT_POSITIONS:
            pos = pos % COUNT_POSITIONS
        if pos == 0:
            result += 1

    return result


def part2(instructions: list[tuple[str, int]]):
    result = 0
    pos = START_POSITION

    for instr in instructions:
        if instr[0] == 'R':
            r = COUNT_POSITIONS - pos
            if r > instr[1]:
                pos += instr[1]
                continue
            new_pos_abs = instr[1] - r
            result += 1 + (new_pos_abs // COUNT_POSITIONS)
            pos = new_pos_abs % COUNT_POSITIONS
        else:
            r = COUNT_POSITIONS if pos == 0 else pos
            if r > instr[1]:
                pos -= instr[1]
                if pos < 0:
                    pos += COUNT_POSITIONS
                continue
            new_pos_abs = instr[1] - r
            result += 1 + (new_pos_abs // COUNT_POSITIONS)
            pos = 0 if new_pos_abs % COUNT_POSITIONS == 0 else COUNT_POSITIONS - \
                (new_pos_abs % COUNT_POSITIONS)

    return result


def run():
    args = sys.stdin.readlines()

    instructions = [(str(l[0]), int(l[1:])) for l in args]

    print(part1(instructions))
    print(part2(instructions))


if __name__ == '__main__':
    run()
