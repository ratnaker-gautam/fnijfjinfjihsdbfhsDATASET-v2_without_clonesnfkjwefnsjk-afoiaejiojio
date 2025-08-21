//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 10000000
#define NUM_THREADS 4

typedef struct {
    int start;
    int end;
} range_t;

void *sum_thread(void *arg) {
    range_t *range = arg;
    int start = range->start;
    int end = range->end;
    int sum = 0;

    for (int i = start; i <= end; i++) {
        sum += i;
    }

    pthread_exit((void *)sum);
}

int main() {
    int num_threads = NUM_THREADS;
    pthread_t threads[NUM_THREADS];
    range_t ranges[NUM_THREADS];

    int range_size = MAX_SIZE / num_threads;

    for (int i = 0; i < num_threads; i++) {
        ranges[i].start = i * range_size;
        ranges[i].end = (i == num_threads - 1)? MAX_SIZE : ((i + 1) * range_size) - 1;
    }

    clock_t start_time = clock();

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, sum_thread, &ranges[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    clock_t end_time = clock();

    double elapsed_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    printf("Sum of 1 to %d: %d\n", MAX_SIZE, *(int *)pthread_join(threads[0], NULL));
    printf("Elapsed time: %lf seconds\n", elapsed_time);

    return 0;
}