import csv
from pathlib import Path

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt


# Читает times.csv и сохраняет график сравнения в graph.png.
def main():
    root = Path(__file__).resolve().parent
    with (root / "times.csv").open(newline="", encoding="utf-8") as file:
        rows = list(csv.DictReader(file))

    sizes = [int(row["n"]) for row in rows]
    insertion = [float(row["insertion_ms"]) for row in rows]
    merging = [float(row["merge_ms"]) for row in rows]

    plt.plot(sizes, insertion, "o-", label="Прямое включение")
    plt.plot(sizes, merging, "o-", label="Слияние")
    plt.xlabel("Количество чисел")
    plt.ylabel("Среднее время сортировки, мс")
    plt.grid(alpha=0.3)
    plt.legend()
    plt.tight_layout()
    plt.savefig(root / "graph.png", dpi=160)


if __name__ == "__main__":
    main()
