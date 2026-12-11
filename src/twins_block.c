/*
 * twins_block.c - HW1 Part A: STATIC BLOCK partition with POSIX threads
 *
 * Count the twin prime pairs (p, p+2) with p+2 <= N, and find the largest
 * pair, using T threads. The candidates are p = 2, 3, ..., N-2, which is the
 * range [2, N-1). Thread i checks ONE contiguous block of candidates:
 *
 *     [2 .......................................... N-2]
 *     | thread 0 | thread 1 | thread 2 | ... | thread T-1 |
 *
 * A thread checks p in its own block; p+2 may lie in the next block,
 * and that is fine: the pair belongs to the thread that owns p.
 *
 * Usage: ./bin/twins_block N T
 *
 * Rules
 *   - Use POSIX threads (pthread_create / pthread_join). No OpenMP.
 *   - Do not change common.h or the output line (print_result).
 *   - Each thread keeps its OWN count and largest. No shared counter.
 *   - Must work for any N >= 0 and any T >= 1, including T > N.
 *
 * Search for "TODO" - there are 4 places to fill in.
 */
#include <pthread.h>
#include "common.h"

typedef struct
{
    int id;       /* thread index 0 .. T-1                                  */
    long lo;      /* first candidate p this thread checks                   */
    long hi;      /* one past the last candidate (range [lo, hi))           */
    long count;   /* OUTPUT: twin pairs (p, p+2) with p in [lo, hi)         */
    long largest; /* OUTPUT: largest such p found by this thread, 0 if none */
} block_arg_t;

static void *worker(void *p)
{
    block_arg_t *a = (block_arg_t *)p;

    /* TODO 1: for every p in [a->lo, a->hi), test whether p and p+2 are both
     *         prime (use is_prime()). Count the pairs and remember the
     *         largest p, in LOCAL variables. Store them in a->count and
     *         a->largest once, at the end.                                   */

    long count = 0;
    long largest = 0;
    for (int i = a->lo; i < a->hi; i++) // every p in [a->lo, a->hi)
    {

        if (is_prime(i) && is_prime(i + 2)) // test p and p+2 are both prime
        {
            count++;
            if (i > largest)
            {
                largest = i; // store the largest number p
            }
        }
    }
    a->count = count;
    a->largest = largest;

    return NULL;
}

int main(int argc, char **argv)
{
    long n = (argc > 1) ? parse_long(argv[1], "N", 0) : DEFAULT_N;
    int t = (argc > 2) ? (int)parse_long(argv[2], "T", 1) : 4;

    pthread_t *tid = malloc(sizeof(pthread_t) * (size_t)t);
    block_arg_t *args = malloc(sizeof(block_arg_t) * (size_t)t);
    if (tid == NULL || args == NULL)
    {
        perror("malloc");
        return EXIT_FAILURE;
    }

    double t0 = now_sec();

    /* TODO 2: split the candidates [2, n-1) into t blocks of (almost) equal
     *         size and fill args[i].id, args[i].lo, args[i].hi.
     *         Hint: let len = number of candidates (it is 0 when n < 4).
     *         Each thread gets len / t candidates; the first (len % t)
     *         threads get one extra.                                        */
    long len;
    if (n >= 4)
    {
        len = n - 3;
    }
    else
    {
        len = 0;
    }

    long base = len / t;
    long remainder = len % t;

    long start = 2;

    for (int i = 0; i < t; i++)
    {
        long block_size = base + (i < remainder ? 1 : 0);

        args[i].id = i;
        args[i].lo = start;
        args[i].hi = start + block_size;

        start += block_size;
    }
    /* TODO 3: start t threads with pthread_create(), thread i runs
     *         worker(&args[i]). Check the return value (non-zero = error).   */
    for (int i = 0; i < t; i++)
    {
        int rc = pthread_create(&tid[i], NULL, worker, &args[i]); // create worker thread
        if (rc != 0)
        {
            fprintf(stderr, "pthread_create failed (%d)\n", rc); // non-zero = error
            for (int j = 0; j < i; j++)
                pthread_join(tid[j], NULL);

            free(tid);
            free(args);
            return 1; // complete
        }
    }
    /* TODO 4: wait for every thread with pthread_join(). Then add up the
     *         counts into total, and take the MAXIMUM of args[i].largest
     *         into largest.                                                  */
    long total = 0;
    long largest = 0;

    for (int i = 0; i < t; i++)
    {
        int rc = pthread_join(tid[i], NULL); // join back to add total

        if (rc != 0) // // non-zero = error
        {
            fprintf(stderr, "pthread_join failed: %d\n", rc);
            free(tid);
            free(args);
            return 1;
        }

        total += args[i].count; // add up counts

        if (args[i].largest > largest)
        {
            largest = args[i].largest; //  and take the MAXIMUM of args[i].largest into largest
        }
    }

    double t1 = now_sec();

    print_result(total, largest, t1 - t0);

    //(void)worker; /* remove these two lines once you use n and worker */
    //(void)n;
    free(tid);
    free(args);
    return 0;
}
