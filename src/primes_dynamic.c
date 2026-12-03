/*
 * primes_dynamic.c - HW1 Part B: DYNAMIC (work queue) partition with POSIX threads
 *
 * Count the primes in [2, N] using T threads.
 * Instead of one fixed block per thread, the numbers are handed out in small
 * chunks of CHUNK numbers. A thread that finishes its chunk asks for the next
 * one, so fast threads simply take more chunks:
 *
 *     [2 .. N]  ->  chunk 0 | chunk 1 | chunk 2 | chunk 3 | ...
 *                   whoever is free takes the next chunk
 *
 * Usage: ./bin/primes_dynamic N T [CHUNK]      (default CHUNK = 1000)
 *
 * Rules
 *   - Use POSIX threads and a pthread mutex. No OpenMP, no atomics.
 *   - Do not change common.h or the output line (print_result).
 *   - Each thread counts into its OWN variable. No shared prime counter.
 *   - Must work for any N >= 0, T >= 1, CHUNK >= 1.
 *
 * Search for "TODO" - there are 3 places to fill in.
 */
#include <pthread.h>
#include "common.h"

/* Shared work queue state. Only touch next_start while holding `lock`. */
static long next_start;   /* first number not handed out yet */
static long limit;        /* one past the last number (n + 1) */
static long chunk;        /* numbers per chunk                */
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

typedef struct {
    int  id;      /* thread index 0 .. T-1                  */
    long count;   /* OUTPUT: primes found by this thread    */
} dyn_arg_t;

/*
 * Hand the caller the next chunk [*lo, *hi).
 * Returns 1 if a chunk was given, 0 if there is no work left.
 */
static int get_chunk(long *lo, long *hi)
{
    /* TODO 1: lock the mutex, take [next_start, min(next_start + chunk, limit)),
     *         advance next_start, unlock. Return 0 if next_start >= limit.
     *         Keep the locked part as short as possible.                     */
    (void)lo;     /* remove these three lines when you implement TODO 1 */
    (void)hi;
    (void)&lock;
    return 0;
}

static void *worker(void *p)
{
    dyn_arg_t *a = (dyn_arg_t *)p;

    /* TODO 2: repeatedly call get_chunk(); count the primes in each chunk
     *         into a local variable; stop when get_chunk() returns 0.
     *         Store the local count in a->count at the end.                  */
    a->count = 0;

    return NULL;
}

int main(int argc, char **argv)
{
    long n = (argc > 1) ? parse_long(argv[1], "N", 0) : DEFAULT_N;
    int  t = (argc > 2) ? (int)parse_long(argv[2], "T", 1) : 4;
    chunk  = (argc > 3) ? parse_long(argv[3], "CHUNK", 1) : 1000;

    next_start = 2;
    limit      = n + 1;

    pthread_t *tid  = malloc(sizeof(pthread_t) * (size_t)t);
    dyn_arg_t *args = malloc(sizeof(dyn_arg_t) * (size_t)t);
    if (tid == NULL || args == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }

    double t0 = now_sec();

    /* TODO 3: create t threads running worker(&args[i]) (set args[i].id),
     *         join them all, and add up args[i].count into total.            */
    long total = 0;

    double t1 = now_sec();

    print_result(total, t1 - t0);

    (void)worker; /* remove these two lines once you call worker in TODO 3 */
    (void)get_chunk;
    free(tid);
    free(args);
    return 0;
}
