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

if __name__ == "__main__":    
    print(part1("day2-input.txt"))