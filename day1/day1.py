import numpy as np

# TODO(sok): Fix file I/O

input = []

# PART 1
counts_values = np.unique_counts(input)
print(counts_values)

high_indices = []
for idx, el in enumerate(counts_values.counts):
    if el == 7 or el == 6:
        print(f"idx: {idx}, el: {el}")
        high_indices.append(idx)

high_first = counts_values.values[high_indices[0]]
high_second = counts_values.values[high_indices[1]]
high_third = counts_values.values[high_indices[2]]

print(f"Highest: {high_first}")
print(f"2nd:     {high_second}")
print(f"3rd:     {high_third}")
print(f"\nMultiplied: {high_first * high_second * high_third}") # = 165807936
print("\n")

# PART 2

low_indices = []
for idx, el in enumerate(counts_values.counts):
    if el == 1 or el == 2:
        print(f"idx: {idx}, el: {el}")
        low_indices.append(idx)

low_first = counts_values.values[low_indices[0]]
low_second = counts_values.values[low_indices[1]]
low_third = counts_values.values[low_indices[2]]

print(f"Lowest: {low_first}")
print(f"2nd:    {low_second}")
print(f"3rd:    {low_third}")
print(f"\nMultiplied: {low_first * low_second * low_third}") # = 302342992
