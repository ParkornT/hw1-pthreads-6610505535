/*
 * common.h - shared helpers for HW1 (DO NOT MODIFY)
 *
 * is_prime()     : deliberately simple trial division, so that checking a
 *                  large number costs more time than checking a small one.
 * now_sec()      : wall-clock time in seconds (monotonic clock).
 * parse_long()   : safe command-line integer parsing.
 * print_result() : the ONE output line that the test and benchmark scripts read.
 */
#ifndef COMMON_H
#define COMMON_H

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DEFAULT_N 10000000L

/* Return 1 if n is prime, 0 otherwise. Cost grows like sqrt(n) for primes. */
static inline int is_prime(long n)
{
    if (n < 2) return 0;
    if (n < 4) return 1;
    if (n % 2 == 0) return 0;
    for (long d = 3; d * d <= n; d += 2)
        if (n % d == 0) return 0;
    return 1;
}

/* Wall-clock time in seconds. Use it around the parallel part only. */
static inline double now_sec(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
}

/* Parse argv value `s` as a long >= min_value, or exit with a message. */
static inline long parse_long(const char *s, const char *name, long min_value)
{
    char *end;
    errno = 0;
    long v = strtol(s, &end, 10);
    if (errno != 0 || *end != '\0' || v < min_value) {
        fprintf(stderr, "Invalid %s: '%s' (must be an integer >= %ld)\n",
                name, s, min_value);
        exit(EXIT_FAILURE);
    }
    return v;
}

/*
 * Print the result in the exact format the scripts expect.
 *   count   : number of twin prime pairs (p, p+2) with p+2 <= N
 *   largest : p of the largest such pair, or 0 if there is none
 */
static inline void print_result(long count, long largest, double seconds)
{
    printf("twins=%ld largest=%ld time=%.6f\n", count, largest, seconds);
}

#endif /* COMMON_H */
