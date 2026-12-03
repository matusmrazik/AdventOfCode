import sys


def run():
    EMPTY = '.'
    TREE = '#'

    args = sys.stdin.readlines()

    map = [line.strip() for line in args]
    rows, cols = len(map), len(map[0])

    # part 1
    squares_count = 0
    for r in range(rows):
        for c in range(cols):
            if map[r][c] == EMPTY:
                continue
            max_square_size = min(rows - r, cols - c)
            for q in range(1, max_square_size):
                if map[r][c+q] == TREE and map[r+q][c] == TREE and map[r+q][c+q] == TREE:
                    squares_count += 1
    print(squares_count)

    # part 2
    rotated_count = 0
    for r in range(rows):
        for c in range(cols):
            if map[r][c] == EMPTY:
                continue
            for rq in range(0, rows - r):
                for cq in range(1, cols - c):
                    p2 = r + rq, c + cq
                    p3 = p2[0] + cq, p2[1] - rq
                    p4 = p3[0] - rq, p3[1] - cq
                    if p3[0] >= rows or p3[1] < 0:
                        continue
                    if p4[0] >= rows or p4[1] < 0:
                        continue
                    if map[p2[0]][p2[1]] == TREE and map[p3[0]][p3[1]] == TREE and map[p4[0]][p4[1]] == TREE:
                        rotated_count += 1
    print(rotated_count)


if __name__ == '__main__':
    run()
