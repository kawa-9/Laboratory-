import csv
import sys
from pathlib import Path

# Читает times.csv и сохраняет график сравнения в graph.png.
def main():
    root = Path(__file__).resolve().parent
    try:
        with (root / "times.csv").open(newline="", encoding="utf-8") as file:
            rows = list(csv.DictReader(file))
    except FileNotFoundError:
        rows = []

    if not rows:
        print("Замеров пока нет. Сначала запустите ./lab3 и выберите пункт 4.", file=sys.stderr)
        return 1

    sizes = [int(row["n"]) for row in rows]
    insertion = [float(row["insertion_ms"]) for row in rows]
    merging = [float(row["merge_ms"]) for row in rows]

    import matplotlib

    matplotlib.use("Agg")
    import matplotlib.pyplot as plt

    plt.plot(sizes, insertion, "o-", label="Прямое включение")
    plt.plot(sizes, merging, "o-", label="Слияние")
    plt.xlabel("Количество чисел")
    plt.ylabel("Среднее время сортировки, мс")
    plt.grid(alpha=0.3)
    plt.legend()
    plt.tight_layout()
    plt.savefig(root / "graph.png", dpi=160)
    return 0


if __name__ == "__main__":
    sys.exit(main())
