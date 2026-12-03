# follow this (roygbv) pattern to traverse the input file

def part1(file_name):
    with open(file_name) as file:
        road = file.read().strip()

    # build a dict for pattern, key = char, value = index
    dct = {}
    pattern = "roygbv"
    for i in range(len(pattern)):
        dct[pattern[i]] = i

    total_steps = 0

    current = 0
    for char in road:
        next = dct[char]
        # if the char is ahead of pattern
        if next > current:
            total_steps += next - current

        # else if the char is behind the pattern
        else:
            total_steps += 6 - current + next

        # we now moved to next position
        current = next

    return total_steps

def part2(file_name):
    with open(file_name) as file:       
        road = file.read().strip()
    
    pattern = "roygbv"
    dct = {}
    for i in range(len(pattern)):
        dct[pattern[i]] = i

    # The greedy backwards order to maximize distance
    greedy_order = "rvbgyo"
    sort_road = ''.join(sorted(road, key=lambda c: greedy_order.index(c)))

    total_steps = 0
    current = 0
    for char in sort_road:
        nxt = dct[char]
        if nxt > current:
            total_steps += nxt - current
        else:
            total_steps += 6 - current + nxt
        current = nxt

    return total_steps


if __name__ == "__main__":
    print(part2("day2-input.txt"))