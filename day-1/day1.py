import collections

with open("day1-data.txt", "r") as file:
    data = [line.strip() for line in file]

top_3 = collections.Counter(data).most_common(3)
print(int(top_3[0][0]) * int(top_3[1][0]) * int(top_3[2][0]))

bottom_3 = collections.Counter(data).most_common()[-3:]
print(int(bottom_3[0][0]) * int(bottom_3[1][0]) * int(bottom_3[2][0]))