/*
 * primes_block.c - HW1 Part A: STATIC BLOCK partition with POSIX threads
 *
 * Count the primes in [2, N] using T threads.
 * Thread i checks ONE contiguous block of numbers:
 *
 *     [2 ............................................ N]
 *     | thread 0 | thread 1 | thread 2 | ... | thread T-1 |
 *
 * Usage: ./bin/primes_block N T
 *
 * Rules
 *   - Use POSIX threads (pthread_create / pthread_join). No OpenMP.
 *   - Do not change common.h or the output line (print_result).
 *   - Each thread counts into its OWN variable. No shared counter.
 *   - Must work for any N >= 0 and any T >= 1, including T > N.
 *
 * Search for "TODO" - there are 4 places to fill in.
 */
#include <pthread.h>
#include "common.h"

typedef struct {
    int  id;      /* thread index 0 .. T-1                      */
    long lo;      /* first number this thread checks            */
    long hi;      /* one past the last number (range [lo, hi))  */
    long count;   /* OUTPUT: number of primes found in [lo, hi) */
} block_arg_t;

static void *worker(void *p)
{
    block_arg_t *a = (block_arg_t *)p;

    /* TODO 1: count the primes in [a->lo, a->hi) using is_prime().
     *         Count into a local variable, then store it in a->count once.  */
    a->count = 0;

    return NULL;
}

int main(int argc, char **argv)
{
    long n = (argc > 1) ? parse_long(argv[1], "N", 0) : DEFAULT_N;
    int  t = (argc > 2) ? (int)parse_long(argv[2], "T", 1) : 4;

    pthread_t   *tid  = malloc(sizeof(pthread_t) * (size_t)t);
    block_arg_t *args = malloc(sizeof(block_arg_t) * (size_t)t);
    if (tid == NULL || args == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }

    double t0 = now_sec();

    /* TODO 2: split the range [2, n+1) into t blocks of (almost) equal size
     *         and fill args[i].id, args[i].lo, args[i].hi.
     *         Hint: let len = number of values in the range (it may be 0).
     *         Each thread gets len / t values; the first (len % t) threads
     *         get one extra value.                                           */

    /* TODO 3: start t threads with pthread_create(), thread i runs
     *         worker(&args[i]). Check the return value (non-zero = error).   */

    /* TODO 4: wait for every thread with pthread_join(), then add up
     *         args[i].count into total.                                      */
    long total = 0;

    double t1 = now_sec();

    print_result(total, t1 - t0);

    (void)worker; /* remove these two lines once you use n and worker */
    (void)n;
    free(tid);
    free(args);
    return 0;
}
