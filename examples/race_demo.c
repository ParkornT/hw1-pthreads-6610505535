/*
 * race_demo.c - why HW1 says "each thread counts into its OWN variable"
 *
 * T threads each add 1 to a shared counter ITERS times, three ways:
 *   1. no lock          -> wrong answer (data race)
 *   2. mutex every time -> correct but slow
 *   3. local + combine  -> correct and fast (what you should do in HW1)
 *
 * Build and run:  make && ./bin/race_demo 4
 */
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ITERS 2000000L

static volatile long shared_counter; /* volatile so the race is visible at -O2 */
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

static double now_sec(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
}

static void *no_lock(void *p)
{
    (void)p;
    for (long i = 0; i < ITERS; i++)
        shared_counter++; /* read-modify-write: NOT atomic */
    return NULL;
}

static void *with_lock(void *p)
{
    (void)p;
    for (long i = 0; i < ITERS; i++)
    {
        pthread_mutex_lock(&lock);
        shared_counter++;
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

static void *local_then_combine(void *p)
{
    long local = 0;
    for (long i = 0; i < ITERS; i++)
        local++;
    pthread_mutex_lock(&lock); /* one lock per thread, not per item */
    shared_counter += local;
    pthread_mutex_unlock(&lock);
    (void)p;
    return NULL;
}

static void run(const char *name, void *(*fn)(void *), int t)
{
    pthread_t *tid = malloc(sizeof(pthread_t) * (size_t)t);
    if (tid == NULL)
    {
        perror("malloc");
        exit(1);
    }

    shared_counter = 0;
    double t0 = now_sec();
    for (int i = 0; i < t; i++)
        pthread_create(&tid[i], NULL, fn, NULL);
    for (int i = 0; i < t; i++)
        pthread_join(tid[i], NULL);
    double t1 = now_sec();

    long expected = ITERS * t;
    printf("%-22s result=%-10ld expected=%-10ld %s  (%.3f s)\n",
           name, shared_counter, expected,
           shared_counter == expected ? "OK   " : "WRONG", t1 - t0);
    free(tid);
}

int main(int argc, char **argv)
{
    int t = (argc > 1) ? atoi(argv[1]) : 4;
    if (t < 1)
        t = 1;

    printf("%d threads x %ld increments\n", t, ITERS);
    run("1. no lock", no_lock, t);
    run("2. mutex every time", with_lock, t);
    run("3. local + combine", local_then_combine, t);
    return 0;
}
