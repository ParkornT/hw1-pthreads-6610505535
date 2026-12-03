#!/usr/bin/env bash
# Correctness test (DO NOT MODIFY).
# Compares primes_block and primes_dynamic with the sequential answer
# for many (N, T, CHUNK) combinations, including tricky edge cases.
set -u

cd "$(dirname "$0")/.."
BIN=bin

count_of() {           # run a program and print only the prime count
    "$@" 2>/dev/null | sed -n 's/^primes=\([0-9]*\) .*/\1/p'
}

pass=0
fail=0

check() {              # check <expected> <label> <command...>
    local expected=$1 label=$2
    shift 2
    local got
    got=$(timeout 60 bash -c '"$@"' _ "$@" 2>/dev/null | sed -n 's/^primes=\([0-9]*\) .*/\1/p')
    if [[ "$got" == "$expected" ]]; then
        pass=$((pass + 1))
    else
        fail=$((fail + 1))
        echo "FAIL  $label   expected=$expected got=${got:-<no output>}"
    fi
}

for n in 0 1 2 3 10 97 100 1000 12345 100000 1000000; do
    expected=$(count_of "$BIN/primes_seq" "$n")
    for t in 1 2 3 4 7 16; do
        check "$expected" "primes_block   N=$n T=$t"         "$BIN/primes_block"   "$n" "$t"
        check "$expected" "primes_dynamic N=$n T=$t CHUNK=1000" "$BIN/primes_dynamic" "$n" "$t"
    done
    for c in 1 7 100000; do
        check "$expected" "primes_dynamic N=$n T=4 CHUNK=$c" "$BIN/primes_dynamic" "$n" 4 "$c"
    done
done

# Known value: there are 664579 primes below 10,000,000
check 664579 "primes_block   N=10000000 T=4" "$BIN/primes_block"   10000000 4
check 664579 "primes_dynamic N=10000000 T=4" "$BIN/primes_dynamic" 10000000 4

echo "--------------------------------------------"
echo "passed: $pass   failed: $fail"
if [[ $fail -ne 0 ]]; then
    exit 1
fi
echo "All tests passed."
