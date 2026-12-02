import sys


def _compute_distances(waypoints: str):
    def distance(src: int, dst: int):
        l = dst - src
        if l < 1:
            l += len(waypoints)
        return l

    distances: dict[str, int] = {}
    for i in range(len(waypoints)):
        for j in range(len(waypoints)):
            distances[waypoints[i] + waypoints[j]] = distance(i, j)

    return distances


def run():
    WAYPOINTS = 'roygbv'
    START_WAYPOINT = 'r'
    DISTANCES = _compute_distances(WAYPOINTS)

    arg = sys.stdin.readline().strip()

    # part 1
    path = f'{START_WAYPOINT}{arg}'
    dist = 0
    for i in range(1, len(path)):
        dist += DISTANCES[path[i-1:i+1]]
    print(dist)

    # part 2
    counts = {x: 0 for x in WAYPOINTS}
    for x in arg:
        counts[x] = counts[x] + 1

    result = 0
    init_pos = WAYPOINTS.index(START_WAYPOINT)
    cur_pos = init_pos
    while True:
        # compute distances to all waypoints from current waypoint
        l = [DISTANCES[f'{WAYPOINTS[cur_pos]}{WAYPOINTS[cur_pos - i]}'] if counts[WAYPOINTS[cur_pos - i]] > 0 else 0
             for i in range(len(WAYPOINTS))]
        m = max(*l)
        # if no waypoint with positive distance is found, exit
        if m == 0:
            break
        # delta index of the max distance waypoint
        diff = l.index(m)
        cur_pos = cur_pos - diff
        if cur_pos < 0:
            cur_pos += len(WAYPOINTS)

        # add distance (moving to the next waypoint) + how long we stay in the same waypoint (that's the count - 1),
        # because staying in the same waypoint is the longest
        result += m + len(WAYPOINTS) * (counts[WAYPOINTS[cur_pos]] - 1)
        counts[WAYPOINTS[cur_pos]] = 0
    print(result)


if __name__ == '__main__':
    run()
