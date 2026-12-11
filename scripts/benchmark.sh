#!/usr/bin/env bash
# Measure run times of the sequential, block and dynamic twin-prime programs.
#
# Usage:  make bench
#   or:   N=10000000 REPEATS=3 THREADS="1 2 4" CHUNK=1000 bash scripts/benchmark.sh
#
# Output: results/timings.csv   (one row per run)
#         results/machine.txt   (CPU information of the machine you ran on)
set -euo pipefail

cd "$(dirname "$0")/.."

N=${N:-10000000}
REPEATS=${REPEATS:-3}
CHUNK=${CHUNK:-1000}

# Default thread counts: 1, 2, 4, 8, ... up to the number of CPUs, plus that number.
if [[ -z "${THREADS:-}" ]]; then
    ncpu=$(nproc)
    THREADS=""
    t=1
    while (( t <= ncpu )); do THREADS+="$t "; t=$(( t * 2 )); done
    (( ncpu & (ncpu - 1) )) && THREADS+="$ncpu"
fi

mkdir -p results
OUT=results/timings.csv

{
    echo "# date: $(date -u '+%Y-%m-%d %H:%M UTC')"
    echo "# nproc: $(nproc)"
    lscpu 2>/dev/null || sysctl -n machdep.cpu.brand_string 2>/dev/null || true
} > results/machine.txt

echo "version,threads,run,time,twins,largest" > "$OUT"

run() {   # run <version> <threads> <rep> <command...>
    local version=$1 threads=$2 rep=$3
    shift 3
    local line time twins largest
    line=$("$@")
    twins=$(sed -n 's/^twins=\([0-9]*\) .*/\1/p' <<< "$line")
    largest=$(sed -n 's/.* largest=\([0-9]*\) .*/\1/p' <<< "$line")
    time=$(sed -n 's/.* time=\([0-9.]*\).*/\1/p' <<< "$line")
    echo "$version,$threads,$rep,$time,$twins,$largest" >> "$OUT"
    printf "  %-8s T=%-3s run %s: %8.3f s  (twins=%s largest=%s)\n" "$version" "$threads" "$rep" "$time" "$twins" "$largest"
}

echo "N=$N  REPEATS=$REPEATS  THREADS=[$THREADS]  CHUNK=$CHUNK  nproc=$(nproc)"

for rep in $(seq 1 "$REPEATS"); do
    run seq 1 "$rep" bin/twins_seq "$N"
    for t in $THREADS; do
        run block   "$t" "$rep" bin/twins_block   "$N" "$t"
        run dynamic "$t" "$rep" bin/twins_dynamic "$N" "$t" "$CHUNK"
    done
done

echo "Saved $OUT and results/machine.txt. Next: make plot"
