"""
Q3 - Knapsack Exhaustive Search: Empirical vs Theoretical Performance Plot
--------------------------------------------------------------------------
Plots the actual running times from the C benchmark (compiled with -O0)
against the theoretical O(2^n) curve to visually confirm exponential growth.
"""

import matplotlib.pyplot as plt
import numpy as np

# Actual benchmark results from q3_knapsack.c (compiled gcc -O0, seed=42)
n_values = [5, 10, 15, 20, 25]
times    = [0.000006, 0.000191, 0.006296, 0.267110, 8.241428]

# Fit the theoretical curve C * 2^n using the last data point
C = times[-1] / (2 ** n_values[-1])
theoretical_times = [C * (2 ** n) for n in n_values]

# Also compute ratio between successive empirical times
ratios = [times[i+1] / times[i] for i in range(len(times)-1)]

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(14, 6))

# ---- Left plot: log-scale comparison ----
ax1.plot(n_values, times, marker='o', label='Empirical Time (s)',
         color='#2196F3', linewidth=2, markersize=8)
ax1.plot(n_values, theoretical_times, marker='s', linestyle='--',
         label=r'Theoretical $O(2^n)$', color='#F44336', linewidth=2)
ax1.set_title('Exhaustive Knapsack: Empirical vs Theoretical', fontsize=13)
ax1.set_xlabel('Number of Items (n)', fontsize=11)
ax1.set_ylabel('Execution Time (seconds)', fontsize=11)
ax1.set_xticks(n_values)
ax1.set_yscale('log')
ax1.grid(True, which="both", ls="--", alpha=0.4)
ax1.legend(fontsize=10)

# ---- Right plot: growth ratio bar chart ----
labels = [f'n={n_values[i]}→{n_values[i+1]}' for i in range(len(ratios))]
colors = ['#4CAF50' if r < 40 else '#FF9800' if r < 50 else '#F44336'
          for r in ratios]
bars = ax2.bar(labels, ratios, color=colors, edgecolor='#333', linewidth=0.8)
ax2.axhline(y=32, color='red', linestyle='--', linewidth=1.5,
            label=r'Expected ratio $2^5 = 32$')
ax2.set_title('Growth Ratio Between Successive n Values', fontsize=13)
ax2.set_xlabel('Transition', fontsize=11)
ax2.set_ylabel('Time Ratio (T(n+5) / T(n))', fontsize=11)
ax2.legend(fontsize=10)

# Annotate bars with values
for bar, ratio in zip(bars, ratios):
    ax2.text(bar.get_x() + bar.get_width()/2, bar.get_height() + 0.5,
             f'{ratio:.1f}x', ha='center', va='bottom', fontsize=10,
             fontweight='bold')

plt.tight_layout()
plt.savefig('knapsack_plot.png', dpi=150)
print("Plot saved as knapsack_plot.png")
print(f"\nGrowth ratios: {[f'{r:.1f}x' for r in ratios]}")
print(f"Expected ratio for step of 5: 2^5 = 32x")
