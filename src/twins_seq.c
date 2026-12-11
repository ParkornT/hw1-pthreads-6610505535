/*
 * twins_seq.c - sequential baseline (DO NOT MODIFY)
 *
 * A twin prime pair is (p, p+2) where both p and p+2 are prime,
 * for example (3,5), (5,7), (11,13), (17,19).
 *
 * Counts the twin prime pairs with p+2 <= N, and finds the largest pair.
 * Usage: ./bin/twins_seq [N]
 */
#include "common.h"

int main(int argc, char **argv)
{
    long n = (argc > 1) ? parse_long(argv[1], "N", 0) : DEFAULT_N;

    double t0 = now_sec();

    long count = 0, largest = 0;
    for (long p = 2; p + 2 <= n; p++) {
        if (is_prime(p) && is_prime(p + 2)) {
            count++;
            largest = p;          /* p grows, so the last pair found is the largest */
        }
    }

    double t1 = now_sec();

    print_result(count, largest, t1 - t0);
    return 0;
}
