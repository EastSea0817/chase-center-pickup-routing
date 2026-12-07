# plot_benchmark.py
# Draws the performance chart from benchmark.csv (written by ./benchmark).
# Python is used ONLY for drawing; all timing is done in C++.
# Usage: py plot_benchmark.py   (needs matplotlib: py -m pip install matplotlib)
import csv
import matplotlib.pyplot as plt

rows = list(csv.DictReader(open("benchmark.csv")))
V = [int(r["vertices"]) for r in rows]
heap = [float(r["heap_ms"]) for r in rows]
arr = [float(r["array_ms"]) for r in rows]

fig, ax = plt.subplots(figsize=(9, 5.5), dpi=150)
ax.plot(V, arr, "o-", color="#c0392b", lw=2.5, label="Array Dijkstra  O(V²)")
ax.plot(V, heap, "o-", color="#2f6fb3", lw=2.5, label="Heap Dijkstra  O((V+E) log V)")
for x, a, h in zip(V, arr, heap):
    ax.annotate(f"{a:.1f} ms", (x, a), textcoords="offset points", xytext=(0, 9), ha="center", color="#c0392b", fontsize=9)
    ax.annotate(f"{h:.2f} ms", (x, h), textcoords="offset points", xytext=(0, -16), ha="center", color="#2f6fb3", fontsize=9)
ax.set_yscale("log")
ax.set_ylim(0.02, 1000)
ax.set_xlabel("Number of intersections in the map (V)")
ax.set_ylabel("Time per Dijkstra run (ms, log scale)")
ax.set_title("Heap vs. array Dijkstra on 4 real map sizes around Chase Center")
ax.set_xticks(V)
ax.set_xticklabels([f"{v:,}\n({r['radius_m']} m)" for v, r in zip(V, rows)])
ax.grid(True, which="major", color="#e5e7eb")
ax.legend(loc="upper left", frameon=False)
ax.text(0.99, 0.03, f"At {V[-1]:,} intersections the heap version is {arr[-1]/heap[-1]:.0f}x faster.",
        transform=ax.transAxes, ha="right", fontsize=10)
for s in ["top", "right"]:
    ax.spines[s].set_visible(False)
fig.tight_layout()
fig.savefig("benchmark_chart.png")
print("Saved benchmark_chart.png")
