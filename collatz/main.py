import sys

import matplotlib.pyplot as plt

heat = {}


def collatz(n):
    step = 0
    max_a = n

    while n != 1:
        if n % 2 == 0:
            n //= 2
        else:
            n = 3 * n + 1

        max_a = max(max_a, n)
        step += 1

    return step, max_a


if sys.argv[1] is None:
    sys.exit()
for i in range(1, (int)(sys.argv[1])):
    step, max_a = collatz(i)

    if step not in heat:
        heat[step] = []

    heat[step].append(i)


asc = dict(sorted(heat.items()))

x = []
y = []

for steps, numbers in asc.items():
    for number in numbers:
        x.append(number)
        y.append(steps)
print(asc)
print(x)
print(y)
print(asc.items())
plt.scatter(x, y, color="red")
plt.xlabel("Starting number")
plt.ylabel("Collatz steps")
plt.title("Collatz stopping times")
plt.grid()
plt.show()
