//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000
#define MAX_THREADS 8

int data[SIZE];

int sum = 0;

void *thread_func(void *arg) {
    int i, start, end;
    int id = (int) arg;
    start = id * SIZE / MAX_THREADS;
    end = (id + 1) * SIZE / MAX_THREADS;

    for (i = start; i < end; i++) {
        data[i] = i * i;
        sum += data[i];
    }

    return NULL;
}

int main() {
    int i;
    pthread_t threads[MAX_THREADS];
    struct timespec start, end;

    for (i = 0; i < SIZE; i++) {
        data[i] = 0;
    }

    clock_gettime(CLOCK_MONOTONIC, &start);

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) i);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    clock_gettime(CLOCK_MONOTONIC, &end);

    printf("Sum: %d\n", sum);

    double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1000000000.0;
    printf("Elapsed time: %.3f seconds\n", elapsed);

    return 0;
}