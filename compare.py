import csv
import random
import statistics
import subprocess
from pathlib import Path

root = Path(__file__).resolve().parent
data = root / "data"
data.mkdir(exist_ok=True)
subprocess.run(["make", "benchmark"], cwd=root, check=True)
rng = random.Random(42)
rows = []

for n in range(1000, 8001, 1000):
    path = data / f"{n}.txt"
    values = [str(rng.randint(-10000, 10000)) for _ in range(n)]
    path.write_text(" ".join(values) + "\n")
    times = []
    for repeat in range(5):
        output = subprocess.check_output([str(root / "benchmark"), str(path)], text=True)
        times.append(list(map(float, output.split())))
    rows.append((n, statistics.median(t[0] for t in times),
                    statistics.median(t[1] for t in times)))

with (root / "times.csv").open("w", newline="") as file:
    writer = csv.writer(file)
    writer.writerow(["n", "insertion_ms", "merge_ms"])
    writer.writerows(rows)

svg = ['<svg xmlns="http://www.w3.org/2000/svg" width="820" height="690">',
       '<rect width="100%" height="100%" fill="white"/>',
       '<g font-family="sans-serif" font-size="14">']
for column, title in enumerate(["Прямое включение", "Слияние"], start=1):
    base = 270 + (column - 1) * 335
    maximum = max(row[column] for row in rows) or 1
    svg.append(f'<text x="80" y="{base-228}" font-size="20">{title} — время, мс</text>')
    for tick in range(5):
        y = base - 50 * tick
        svg.append(f'<path d="M80 {y}H770" stroke="#ddd"/>')
        svg.append(f'<text x="70" y="{y+4}" text-anchor="end">{maximum*tick/4:.3f}</text>')
    points = []
    for i, row in enumerate(rows):
        x = 88 + 95 * i
        y = base - 200 * row[column] / maximum
        points.append(f"{x},{y}")
        svg.append(f'<circle cx="{x}" cy="{y}" r="4" fill="#285f98"/>')
        svg.append(f'<text x="{x}" y="{base+22}" text-anchor="middle">{row[0]}</text>')
    svg.append(f'<polyline points="{" ".join(points)}" fill="none" stroke="#285f98"/>')
    svg.append(f'<text x="340" y="{base+49}">Количество чисел</text>')
svg.append("</g></svg>")
(root / "comparison.svg").write_text("\n".join(svg), encoding="utf-8")
print("Результаты: times.csv и comparison.svg")
print("При прямом включении поиск места для вставки на случайных данных занимает")
print("в среднем O(n²) за всю сортировку. При слиянии каждый из O(log n) уровней")
print("обрабатывает O(n) узлов. Итого O(n log n).")
