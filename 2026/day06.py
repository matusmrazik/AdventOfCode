import sys
from typing import Callable


def part1(graph: dict[str, set[str]]):
    result = None
    g = {k: v.copy() for k, v in graph.items()}
    while True:
        edge_nodes = set(k for k, v in g.items() if len(v) < 4)
        g = {k: v.difference(edge_nodes)
             for k, v in g.items() if k not in edge_nodes}
        if len(g) == 1:
            result = list(g.keys())[0]
            break
    return result


def part2(graph: dict[str, set[str]]):
    coords: dict[str, tuple[int, int]] = {}

    node = [k for k, v in graph.items() if len(v) == 2][0]
    row_nodes = [node]
    coords[node] = (0, 0)
    while True:
        n2 = [k for k in graph[node] if len(graph[k]) == 2 and k not in coords]
        if len(n2) > 0:
            node = n2[0]
            coords[node] = (len(row_nodes), 0)
            row_nodes.append(node)
            break
        n3 = [k for k in graph[node] if len(graph[k]) == 3 and k not in coords]
        if len(n3) > 0:
            node = n3[0]
            coords[node] = (len(row_nodes), 0)
            row_nodes.append(node)

    col = 0
    while True:
        new_row_nodes: list[str] = []
        col += 1
        for row in range(len(row_nodes)):
            node = row_nodes[row]
            neighbors = [k for k in graph[node] if k not in coords]
            if len(neighbors) == 0:
                break
            neighbor = neighbors[0]
            new_row_nodes.append(neighbor)
            coords[neighbor] = (row, col)
        if len(new_row_nodes) == 0:
            break
        row_nodes = new_row_nodes

    N = col

    transformations: list[Callable[[tuple[int, int]], tuple[int, int]]] = [
        lambda p: (p[0], p[1]),
        lambda p: (p[1], p[0]),
        lambda p: (p[0], N - 1 - p[1]),
        lambda p: (p[1], N - 1 - p[0]),
        lambda p: (N - 1 - p[0], N - 1 - p[1]),
        lambda p: (N - 1 - p[1], N - 1 - p[0]),
        lambda p: (N - 1 - p[0], p[1]),
        lambda p: (N - 1 - p[1], p[0]),
    ]

    IDS = {'1': (47, 30), '2': (29, 59), '3': (56, 35)}
    ID = '2026'

    for t in transformations:
        dx, dy = None, None
        ok = True
        for id, c in IDS.items():
            p1 = t(coords[id])
            if dx is None:
                dx = c[0] - p1[0]
                dy = c[1] - p1[1]
                continue
            if c[0] - p1[0] != dx or c[1] - p1[1] != dy:
                ok = False
                break
        if ok:
            c = t(coords[ID])
            c = c[0] + dx, c[1] + dy
            return f'{c[0]},{c[1]}'

    return None


def run():
    args = sys.stdin.readlines()

    graph: dict[str, set[str]] = {}
    for arg in args:
        line = arg.strip()
        src, dsts = line.split('-')
        for dst in dsts.split(','):
            if src not in graph:
                graph[src] = set([dst])
            else:
                graph[src].add(dst)
            if dst not in graph:
                graph[dst] = set([src])
            else:
                graph[dst].add(src)

    print(part1(graph))
    print(part2(graph))


if __name__ == '__main__':
    run()
