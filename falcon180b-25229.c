//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 8

int arr[MAX_SIZE];
int result[MAX_THREADS];

void init_array() {
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i] = i;
    }
}

void *thread_func(void *param) {
    int thread_id = *(int *) param;
    int start_index = thread_id * MAX_SIZE / MAX_THREADS;
    int end_index = (thread_id + 1) * MAX_SIZE / MAX_THREADS - 1;

    int sum = 0;
    for (int i = start_index; i <= end_index; i++) {
        sum += arr[i];
    }

    result[thread_id] = sum;

    return NULL;
}

int main() {
    int num_threads = MAX_THREADS;
    pthread_t threads[MAX_THREADS];

    init_array();

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) &i);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    clock_gettime(CLOCK_MONOTONIC, &end);

    double elapsed_time = (end.tv_sec - start.tv_sec) * 1000.0 + (end.tv_nsec - start.tv_nsec) / 1000000.0;

    printf("Elapsed time: %.2f ms\n", elapsed_time);

    for (int i = 0; i < num_threads; i++) {
        printf("Thread %d result: %d\n", i, result[i]);
    }

    return 0;
}