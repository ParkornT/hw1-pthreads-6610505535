#!/usr/bin/env bash
# Correctness test and auto score (DO NOT MODIFY).
# Compares twins_block and twins_dynamic with the sequential answer
# (number of twin prime pairs AND the largest pair) for many
# (N, T, CHUNK) combinations, including tricky edge cases.
#
# Score (correctness only, 50 points):
#   Part A  twins_block    25 points x (tests passed / tests)
#   Part B  twins_dynamic  25 points x (tests passed / tests)
# The other 50 points (results, report, code quality) are graded by the instructor.
set -u

cd "$(dirname "$0")/.."
BIN=bin

answer_of() {          # run a program and print "count largest"
    "$@" 2>/dev/null | sed -n 's/^twins=\([0-9]*\) largest=\([0-9]*\) .*/\1 \2/p'
}

pass_a=0; fail_a=0; zero_a=0
pass_b=0; fail_b=0; zero_b=0

check() {              # check <A|B> <expected "count largest"> <label> <command...>
    local part=$1 expected=$2 label=$3
    shift 3
    local got
    got=$(timeout 60 bash -c '"$@"' _ "$@" 2>/dev/null | sed -n 's/^twins=\([0-9]*\) largest=\([0-9]*\) .*/\1 \2/p')
    if [[ "$got" == "$expected" && "$expected" == "0 0" ]]; then
        # N < 5: an unfinished program that always prints 0 also "passes" these,
        # so they only count if some real test passes too (see below)
        if [[ $part == A ]]; then zero_a=$((zero_a + 1)); else zero_b=$((zero_b + 1)); fi
    elif [[ "$got" == "$expected" ]]; then
        if [[ $part == A ]]; then pass_a=$((pass_a + 1)); else pass_b=$((pass_b + 1)); fi
    else
        if [[ $part == A ]]; then fail_a=$((fail_a + 1)); else fail_b=$((fail_b + 1)); fi
        echo "FAIL  $label   expected (twins largest)=$expected got=${got:-<no output>}"
    fi
}

for n in 0 1 2 3 4 5 7 10 100 1000 12345 100000 1000000; do
    expected=$(answer_of "$BIN/twins_seq" "$n")
    for t in 1 2 3 4 7 16; do
        check A "$expected" "twins_block   N=$n T=$t"            "$BIN/twins_block"   "$n" "$t"
        check B "$expected" "twins_dynamic N=$n T=$t CHUNK=1000" "$BIN/twins_dynamic" "$n" "$t"
    done
    for c in 1 7 100000; do
        check B "$expected" "twins_dynamic N=$n T=4 CHUNK=$c" "$BIN/twins_dynamic" "$n" 4 "$c"
    done
done

# Known value: 58980 twin prime pairs below 10,000,000; the largest is (9999971, 9999973)
check A "58980 9999971" "twins_block   N=10000000 T=4" "$BIN/twins_block"   10000000 4
check B "58980 9999971" "twins_dynamic N=10000000 T=4" "$BIN/twins_dynamic" 10000000 4

if (( pass_a > 0 )); then pass_a=$((pass_a + zero_a)); else fail_a=$((fail_a + zero_a)); fi
if (( pass_b > 0 )); then pass_b=$((pass_b + zero_b)); else fail_b=$((fail_b + zero_b)); fi
total_a=$((pass_a + fail_a)); total_b=$((pass_b + fail_b))
score_a=$(awk -v p=$pass_a -v t=$total_a 'BEGIN{printf "%.1f", 25*p/t}')
score_b=$(awk -v p=$pass_b -v t=$total_b 'BEGIN{printf "%.1f", 25*p/t}')
score=$(awk -v a="$score_a" -v b="$score_b" 'BEGIN{printf "%.1f", a+b}')

echo "--------------------------------------------"
echo "Part A (block):   passed $pass_a/$total_a   score $score_a/25"
echo "Part B (dynamic): passed $pass_b/$total_b   score $score_b/25"
echo "CORRECTNESS SCORE: $score/50"
echo "passed: $((pass_a + pass_b))   failed: $((fail_a + fail_b))"

# Show the score on the GitHub Actions run page
if [[ -n "${GITHUB_STEP_SUMMARY:-}" ]]; then
    {
        echo "## HW1 correctness score: $score / 50"
        echo
        echo "| Part | Tests passed | Score |"
        echo "|---|---:|---:|"
        echo "| A: twins_block | $pass_a / $total_a | $score_a / 25 |"
        echo "| B: twins_dynamic | $pass_b / $total_b | $score_b / 25 |"
        echo
        echo "_The other 50 points (results, report Q1-Q5, code quality) are graded by the instructor after the deadline._"
    } >> "$GITHUB_STEP_SUMMARY"
fi

if [[ $((fail_a + fail_b)) -ne 0 ]]; then
    exit 1
fi
echo "All tests passed."
