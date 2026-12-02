# In this list, the three most common IDs are 76, 57, and 43. Surely, these are the IDs for the gizmos, contraptions, and apparatuses! (Multiplying these IDs together gives 186276.)

# Analyze your list of IDs. What do you get if you multiply together the three IDs which appear most often?
import heapq

def solve_part_1(file_name):
    lines = []

    with open(file_name) as file:
        for line in file:
            # print(line)
            lines.append(line.rstrip())

    dct = {}

    # convert the list to a dict
    # turn all negative value to make it max heap later
    for i in range(len(lines)):
        if lines[i] not in dct:
            dct[lines[i]] = -1
        else:
            dct[lines[i]] -= 1

    print(dct)


    # make dict into max heap
    max_heap = [(val, key) for key, val in dct.items()]
    heapq.heapify(max_heap)

    num_lst = []
    j = 0
    
    # pop 3 times
    while j <= 2:
        top_val, top_key = heapq.heappop(max_heap)
        num_lst.append(int(top_key))
        j += 1
    print(len(num_lst), "len")

    total = 1

    for num in num_lst:
        print(num)
        total *= num

    return total


def solve_part_2(file_name):
    lines = []

    with open(file_name) as file:
        for line in file:
            # print(line)
            lines.append(line.rstrip())

    dct = {}

    # convert the list to a dict    
    for i in range(len(lines)):
        if lines[i] not in dct:
            dct[lines[i]] = 1
        else:
            dct[lines[i]] += 1

    print(dct)


    # make dict into min heap
    min_heap = [(val, key) for key, val in dct.items()]
    heapq.heapify(min_heap)

    num_lst = []
    j = 0
    
    # pop 3 times
    while j <= 2:
        top_val, top_key = heapq.heappop(min_heap)
        num_lst.append(int(top_key))
        j += 1
    print(len(num_lst), "len")

    total = 1

    for num in num_lst:
        print(num)
        total *= num

    return total


if __name__ == "__main__":
    # print(solve_part_1("puzzle1-input.txt"))
    print(solve_part_2("puzzle1-input.txt"))