"""Run from Benchmark after saving results/results.csv. Requires matplotlib."""
import csv
from pathlib import Path
import matplotlib.pyplot as plt

folder = Path(__file__).resolve().parent / 'results'
with (folder / 'results.csv').open() as source:
    rows = [r for r in csv.DictReader(source) if r['test'] == 'V5_graph']
fig, ax = plt.subplots(figsize=(9, 5), layout='constrained')
for algo, color in [('BubbleSortClassic', '#c84925'), ('std::sort', '#006c82')]:
    points = sorted((int(r['size']), float(r['median'])) for r in rows if r['algorithm'] == algo)
    ax.plot(*zip(*points), 'o-', color=color, linewidth=2, label=algo)
ax.set_yscale('log')
ax.set_xticks([1000, 2000, 4000, 8000, 16000])
ax.set(xlabel='Число элементов', ylabel='Медиана, мкс (логарифмическая шкала)')
ax.set_title('Время сортировки случайных целых чисел', loc='left', pad=15)
ax.grid(alpha=.25)
ax.legend()
fig.savefig(folder / 'graph.png', dpi=150)
