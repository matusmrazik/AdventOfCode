import sys


def compute_instructions(code: str):
    for dl in range(1, len(code)):
        dl_ok = True
        for pos in range(dl):
            c = '?'
            for i in range(pos, len(code), dl):
                if code[i] == '?':
                    continue
                if c == '?':
                    c = code[i]
                    continue
                if code[i] != c:
                    dl_ok = False
                    break
            if not dl_ok:
                break
        if dl_ok:
            return dl
    return len(code)


def run():
    args = sys.stdin.readlines()

    # part 1
    codes = [l.strip() for l in args]
    count = 0
    for code in codes:
        count += compute_instructions(code)
    print(count)

    # part 2
    code = ''.join(codes)
    print(compute_instructions(code))


if __name__ == '__main__':
    run()
