str = "roygbv"
with open("day2-data.txt", "r") as file:
    data = [line.strip() for line in file][0]

def total_distance(str, data):
    sum = 0
    for i in range(len(data)):
        if str[0] == data[i]:
            idx = str.index(data[i]) + len(str)
        else:
            idx = str.index(data[i])
        sum += idx
        str = str[idx:] + str[:idx]
    return sum


og_str = "roygbv"
distances = {}
for i in range(1, len(og_str)):
    distances[og_str[i]] = i
distances[og_str[0]] = len(og_str)

new_str = ""
for c in sorted(distances, key=distances.get, reverse=True):
    while c in data:
        new_str += c
        data = data.replace(c, "", 1)

total = total_distance(og_str, new_str)
print(f"Total distance: {total}")