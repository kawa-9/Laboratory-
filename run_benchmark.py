import matplotlib.pyplot as plt

fig, (small, large) = plt.subplots(1, 2, figsize=(12, 5))

with open("times.txt") as file:
    rows = [line.split() for line in file]

for column, name in [(1, "Прямое включение"), (2, "Слияние")]:
    x1, y1 = [], []
    x2, y2 = [], []
    for row in rows:
        n = int(row[0])
        ms = float(row[column])
        if n < 500:
            x1.append(n)
            y1.append(ms * 1000)
        else:
            x2.append(n)
            y2.append(ms)
    small.plot(x1, y1, "o-", label=name)
    large.plot(x2, y2, "o-", label=name)

small.set_title("Малые наборы (среднее за 99 замеров)")
small.set_ylabel("Время, мкс")
large.set_title("Большие наборы (один замер)")
large.set_ylabel("Время, мс (логарифмическая шкала)")
large.set_yscale("log")

for ax in (small, large):
    ax.set_xlabel("Количество чисел")
    ax.grid(alpha=0.3)
    ax.legend()

plt.tight_layout()
plt.savefig("graph.png", dpi=150)
plt.show()
