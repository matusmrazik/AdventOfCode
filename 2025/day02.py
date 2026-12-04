import sys


def part1(ranges: list[tuple[int, int]]):
    result = 0

    for rng in ranges:
        for i in range(rng[0], rng[1] + 1):
            digits = len(str(i))
            if digits % 2 != 0:
                continue
            mask = 10 ** (digits // 2)
            if (i // mask) == (i % mask):
                result += i

    return result


def part2(ranges: list[tuple[int, int]]):
    result = 0

    for rng in ranges:
        for i in range(rng[0], rng[1] + 1):
            digits = len(str(i))
            ok = True
            for chunk_count in range(2, digits + 1):
                if digits % chunk_count != 0:
                    continue
                mask = 10 ** (digits // chunk_count)
                chunk = i % mask
                temp = chunk
                for j in range(1, chunk_count):
                    temp = temp * mask + chunk
                if temp == i:
                    ok = False
                    break
            if not ok:
                result += i

    return result


def run():
    arg = sys.stdin.readline().strip()

    ranges = [tuple(int(y) for y in x.split('-')) for x in arg.split(',')]

    print(part1(ranges))
    print(part2(ranges))


if __name__ == '__main__':
    run()
