import sys
import functools
import operator


def run():
    args = sys.stdin.readlines()

    d: dict[str, int] = {}
    for line in args:
        item = line.strip()
        if item not in d:
            d[item] = 1
        else:
            d[item] = d[item] + 1

    l = list(d.keys())
    l.sort(key=lambda x: d[x])

    # part 1
    most_common = list(int(x) for x in l[:-4:-1])
    print(functools.reduce(operator.mul, most_common, 1))

    # part 2
    least_common = list(int(x) for x in l[:3])
    print(functools.reduce(operator.mul, least_common, 1))


if __name__ == '__main__':
    run()
