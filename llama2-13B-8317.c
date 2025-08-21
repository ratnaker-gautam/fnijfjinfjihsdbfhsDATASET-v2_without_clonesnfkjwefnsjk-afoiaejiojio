//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <time.h>

#define ARRAY_SIZE 100000
#define THREAD_COUNT 4

void *async_computation(void *arg) {
    int *array = arg;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = array[i] * 2;
    }
    return NULL;
}

int main() {
    int array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = i;
    }

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    // Sequential computation
    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_t thread;
        pthread_create(&thread, NULL, async_computation, (void *)array);
        pthread_join(thread, NULL);
    }

    clock_gettime(CLOCK_MONOTONIC, &end);
    double sequential_time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1000000000;

    // Asynchronous computation
    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_t thread;
        pthread_create(&thread, NULL, async_computation, (void *)array);
    }

    clock_gettime(CLOCK_MONOTONIC, &end);
    double asynchronous_time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1000000000;

    printf("Sequential computation time: %f seconds\n", sequential_time);
    printf("Asynchronous computation time: %f seconds\n", asynchronous_time);

    return 0;
}