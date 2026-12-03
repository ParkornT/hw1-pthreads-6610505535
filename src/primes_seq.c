/*
 * primes_seq.c - sequential baseline (DO NOT MODIFY)
 *
 * Counts the prime numbers in [2, N].
 * Usage: ./bin/primes_seq [N]
 */
#include "common.h"

int main(int argc, char **argv)
{
    long n = (argc > 1) ? parse_long(argv[1], "N", 0) : DEFAULT_N;

    double t0 = now_sec();

    long count = 0;
    for (long i = 2; i <= n; i++)
        count += is_prime(i);

    double t1 = now_sec();

    print_result(count, t1 - t0);
    return 0;
}
