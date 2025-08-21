//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_SIZE 100000
#define MAX_THREADS 4

typedef struct {
    int start;
    int end;
} range_t;

void *thread_func(void *arg) {
    range_t *range = arg;
    int start = range->start;
    int end = range->end;
    int sum = 0;

    for (int i = start; i <= end; i++) {
        sum += i;
    }

    return (void *)sum;
}

int main() {
    int size = MAX_SIZE;
    int num_threads = MAX_THREADS;
    int *array = malloc(size * sizeof(int));

    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 1000;
    }

    range_t ranges[num_threads];
    int range_size = size / num_threads;

    for (int i = 0; i < num_threads; i++) {
        ranges[i].start = i * range_size;
        ranges[i].end = (i == num_threads - 1)? size : (i + 1) * range_size;
    }

    pthread_t threads[num_threads];
    void *results[num_threads];

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_func, &ranges[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], &results[i]);
        printf("Thread %d computed sum: %d\n", i, *(int *)results[i]);
    }

    free(array);
    return 0;
}