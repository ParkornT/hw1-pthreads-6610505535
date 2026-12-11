#!/usr/bin/env python3
"""
Read results/timings.csv and draw the speedup and efficiency plots.

    speedup(T)    = median time of twins_seq / median time with T threads
    efficiency(T) = speedup(T) / T

Usage:  make plot      (or: python3 scripts/plot_speedup.py [csv] [png])
Output: results/speedup.png  and a Markdown table printed to the terminal
        (copy the table into report/REPORT.md).
"""
import csv
import statistics
import sys
from collections import defaultdict

import matplotlib

matplotlib.use("Agg")  # no display needed (works in Codespaces)
import matplotlib.pyplot as plt

csv_path = sys.argv[1] if len(sys.argv) > 1 else "results/timings.csv"
png_path = sys.argv[2] if len(sys.argv) > 2 else "results/speedup.png"

times = defaultdict(list)  # (version, threads) -> [seconds, ...]
with open(csv_path, newline="") as f:
    for row in csv.DictReader(f):
        times[(row["version"], int(row["threads"]))].append(float(row["time"]))

if ("seq", 1) not in times:
    sys.exit("No 'seq' rows in %s - run 'make bench' first." % csv_path)

t_seq = statistics.median(times[("seq", 1)])
versions = ["block", "dynamic"]
threads = sorted({t for (v, t) in times if v in versions})

med = {k: statistics.median(v) for k, v in times.items()}
speedup = {v: [t_seq / med[(v, t)] for t in threads] for v in versions}
eff = {v: [s / t for s, t in zip(speedup[v], threads)] for v in versions}

# ---- Markdown table for the report ----------------------------------------
print("Sequential time (median): %.3f s\n" % t_seq)
print("| Threads | Block time (s) | Block speedup | Block eff. "
      "| Dynamic time (s) | Dynamic speedup | Dynamic eff. |")
print("|---:|---:|---:|---:|---:|---:|---:|")
for i, t in enumerate(threads):
    print("| %d | %.3f | %.2f | %.2f | %.3f | %.2f | %.2f |" % (
        t,
        med[("block", t)], speedup["block"][i], eff["block"][i],
        med[("dynamic", t)], speedup["dynamic"][i], eff["dynamic"][i]))

# ---- Plot ------------------------------------------------------------------
fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(11, 4.2))
style = {"block": dict(marker="o", color="#d1495b"),
         "dynamic": dict(marker="s", color="#00798c")}

ax1.plot(threads, threads, "--", color="gray", label="ideal (linear)")
for v in versions:
    ax1.plot(threads, speedup[v], label=v, **style[v])
ax1.set_xlabel("Threads")
ax1.set_ylabel("Speedup  (T_seq / T_parallel)")
ax1.set_title("Speedup")
ax1.set_xticks(threads)
ax1.grid(alpha=0.3)
ax1.legend()

ax2.axhline(1.0, linestyle="--", color="gray", label="ideal")
for v in versions:
    ax2.plot(threads, eff[v], label=v, **style[v])
ax2.set_xlabel("Threads")
ax2.set_ylabel("Efficiency  (speedup / threads)")
ax2.set_title("Efficiency")
ax2.set_xticks(threads)
ax2.set_ylim(0, 1.15)
ax2.grid(alpha=0.3)
ax2.legend()

fig.suptitle("Counting twin primes, sequential time = %.2f s" % t_seq)
fig.tight_layout()
fig.savefig(png_path, dpi=150)
print("\nSaved %s" % png_path)
