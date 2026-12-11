/*
 * hello_pthreads.c - warm-up example (read this first)
 *
 * Shows the three things you need for HW1:
 *   1. pass a different argument struct to each thread,
 *   2. start threads with pthread_create(),
 *   3. wait for them with pthread_join() and collect their results.
 *
 * Build and run:  make && ./bin/hello_pthreads 4
 */
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int id;      /* input:  which thread am I?        */
    long result; /* output: written by the thread     */
} arg_t;

static void *say_hello(void *p)
{
    arg_t *a = (arg_t *)p;
    printf("Hello from thread %d\n", a->id);
    a->result = (long)a->id * a->id; /* some "work": id squared */
    return NULL;
}

int main(int argc, char **argv)
{
    int t = (argc > 1) ? atoi(argv[1]) : 4;
    if (t < 1)
        t = 1;

    pthread_t *tid = malloc(sizeof(pthread_t) * (size_t)t);
    arg_t *args = malloc(sizeof(arg_t) * (size_t)t);
    if (tid == NULL || args == NULL)
    {
        perror("malloc");
        return 1;
    }

    /* 1 + 2: one argument struct per thread, then create the thread */
    for (int i = 0; i < t; i++)
    {
        args[i].id = i;
        args[i].result = 0;
        int rc = pthread_create(&tid[i], NULL, say_hello, &args[i]);
        if (rc != 0)
        {
            fprintf(stderr, "pthread_create failed (%d)\n", rc);
            return 1;
        }
    }

    /* 3: join every thread, THEN it is safe to read args[i].result */
    long sum = 0;
    for (int i = 0; i < t; i++)
    {
        pthread_join(tid[i], NULL);
        sum += args[i].result;
    }

    printf("Sum of squares of thread ids = %ld\n", sum);
    printf("(Run it again: the 'Hello' lines may come out in a different order.)\n");

    free(tid);
    free(args);
    return 0;
}
