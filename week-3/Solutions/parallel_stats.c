#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <limits.h>

#define ARRAY_SIZE   1000000
#define NUM_THREADS  4

typedef struct {
    /* --- Inputs: set by main before creating the thread --- */
    long  start;
    long  end;          /* exclusive */
    int  *array;

    /* --- Outputs: written by the thread, read by main after join --- */
    long  partial_sum;
    int   partial_min;
    int   partial_max;
} chunk_args_t;

void *worker(void *arg) {
    chunk_args_t *d = (chunk_args_t *)arg;

    long sum = 0;
    int  mn  = INT_MAX;
    int  mx  = INT_MIN;

    for (long i = d->start; i < d->end; i++) {
        int v = d->array[i];
        sum += v;
        if (v < mn) mn = v;
        if (v > mx) mx = v;
    }

    d->partial_sum = sum;
    d->partial_min = mn;
    d->partial_max = mx;
    return NULL;   /* main reads results from the struct, no return value needed */
}

int main(void)
{
    int *array = malloc(ARRAY_SIZE * sizeof(int));

    srand(42);

    for (long i = 0; i < ARRAY_SIZE; i++) {
        if (i % 100000 == 0)
            array[i] = 100000;
        else if (i % 77777 == 0)
            array[i] = -100000;
        else
            array[i] = rand() % 2001 - 1000;
    }

    //for verification
    long serial_sum = 0;
    int serial_min = INT_MAX;
    int serial_max = INT_MIN;

    for (long i = 0; i < ARRAY_SIZE; i++) {
        int v = array[i];

        serial_sum += v;

        if (v < serial_min)
            serial_min = v;

        if (v > serial_max)
            serial_max = v;
    }
    
    long chunk = ARRAY_SIZE / NUM_THREADS;
    pthread_t threads[NUM_THREADS];
    chunk_args_t args[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        args[i].array = array;
        args[i].start = i * chunk;

        args[i].end   = (i == NUM_THREADS - 1) ? ARRAY_SIZE : (i + 1) * chunk;
        pthread_create(&threads[i],
                       NULL,
                       worker,
                       &args[i]);
    }

    long total_sum = 0;
    int global_min = INT_MAX;
    int global_max = INT_MIN;

    for (int i = 0; i < NUM_THREADS; i++) {

        pthread_join(threads[i], NULL);

        total_sum += args[i].partial_sum;

        if (args[i].partial_min < global_min)
            global_min = args[i].partial_min;

        if (args[i].partial_max > global_max)
            global_max = args[i].partial_max;

        printf("Thread %d:\n", i);
        printf("  Sum = %ld\n", args[i].partial_sum);
        printf("  Min = %d\n", args[i].partial_min);
        printf("  Max = %d\n\n", args[i].partial_max);
    }

    double average = (double)total_sum / ARRAY_SIZE;

    printf("=== Parallel Statistics ===\n");
    printf("Sum     = %ld\n", total_sum);
    printf("Min     = %d\n", global_min);
    printf("Max     = %d\n", global_max);
    printf("Average = %.2f\n\n", average);

    printf("=== Serial Verification ===\n");
    printf("Sum = %ld\n", serial_sum);
    printf("Min = %d\n", serial_min);
    printf("Max = %d\n\n", serial_max);

    if (total_sum == serial_sum &&
        global_min == serial_min &&
        global_max == serial_max)
        printf("SUCCESS: parallel result matches serial result\n");
    else
        printf("FAIL: results do not match\n");

    free(array);

    return 0;
}