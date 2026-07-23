import math
from pathlib import Path

import pandas as pd
import matplotlib.pyplot as plt

RESULTS_DIR = Path(__file__).resolve().parent.parent / 'results'
PLOTS_DIR = RESULTS_DIR / 'plots'
PLOTS_DIR.mkdir(parents=True, exist_ok=True)

df = pd.read_csv(RESULTS_DIR / 'sorting_benchmark.csv')

array_types = list(df['ArrayType'].dropna().unique())
algorithms = list(df['Algorithm'].dropna().unique())

ncols_time = 2
nrows_time = math.ceil(len(array_types) / ncols_time)

fig_time, axes_time = plt.subplots(nrows_time, ncols_time, figsize=(16, 5 * nrows_time))
axes_time = axes_time.flatten()

for idx, array_type in enumerate(array_types):
    data = df[df['ArrayType'] == array_type].sort_values('Size')

    for algo in algorithms:
        algo_data = data[data['Algorithm'] == algo].sort_values('Size')
        if not algo_data.empty:
            axes_time[idx].plot(algo_data['Size'], algo_data['TimeMs'], marker='o', linewidth=2, label=algo)

    axes_time[idx].set_title(f'{array_type}')
    axes_time[idx].set_xlabel('Размер массива')
    axes_time[idx].set_ylabel('Время, мс')
    axes_time[idx].set_xscale('log')
    axes_time[idx].set_yscale('log')
    axes_time[idx].set_xlim(100, 3000)
    axes_time[idx].grid(True, alpha=0.3, which='both')
    axes_time[idx].legend()

for idx in range(len(array_types), len(axes_time)):
    axes_time[idx].axis('off')

plt.tight_layout()
plt.savefig(PLOTS_DIR / 'sorting_time_plots.png', dpi=150, bbox_inches='tight')
plt.show()

ncols_cmp = 2
nrows_cmp = math.ceil(len(array_types) / ncols_cmp)

fig_cmp, axes_cmp = plt.subplots(nrows_cmp, ncols_cmp, figsize=(16, 5 * nrows_cmp))
axes_cmp = axes_cmp.flatten()

for idx, array_type in enumerate(array_types):
    data = df[df['ArrayType'] == array_type].sort_values('Size')

    for algo in algorithms:
        algo_data = data[data['Algorithm'] == algo].sort_values('Size')
        if not algo_data.empty:
            axes_cmp[idx].plot(algo_data['Size'], algo_data['Comparisons'], marker='o', linewidth=2, label=algo)

    axes_cmp[idx].set_title(f'{array_type}')
    axes_cmp[idx].set_xlabel('Размер массива')
    axes_cmp[idx].set_ylabel('Количество сравнений')
    axes_cmp[idx].set_xscale('log')
    axes_cmp[idx].set_yscale('log')
    axes_cmp[idx].set_xlim(100, 3000)
    axes_cmp[idx].grid(True, alpha=0.3, which='both')
    axes_cmp[idx].legend()

for idx in range(len(array_types), len(axes_cmp)):
    axes_cmp[idx].axis('off')

plt.tight_layout()
plt.savefig(PLOTS_DIR / 'sorting_comparisons_plots.png', dpi=150, bbox_inches='tight')
plt.show()