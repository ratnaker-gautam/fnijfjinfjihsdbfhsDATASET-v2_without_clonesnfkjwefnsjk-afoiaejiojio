//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 8

int arr[MAX_SIZE];

void init_array() {
    int i;
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = i;
    }
}

void* thread_func(void* arg) {
    int start = *((int*) arg);
    int end = start + MAX_SIZE / MAX_THREADS;

    int sum = 0;

    for (int i = start; i < end; i++) {
        sum += arr[i];
    }

    return (void*) sum;
}

int main() {
    int num_threads = MAX_THREADS;

    pthread_t threads[MAX_THREADS];
    int thread_args[MAX_THREADS];

    init_array();

    clock_t start_time = clock();

    int thread_id = 0;
    for (int i = 0; i < MAX_THREADS; i++) {
        thread_args[i] = i * MAX_SIZE / MAX_THREADS;
        pthread_create(&threads[i], NULL, thread_func, &thread_args[i]);
        thread_id++;
    }

    void* result;
    int sum = 0;

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], &result);
        sum += *((int*) result);
    }

    clock_t end_time = clock();
    double elapsed_time = (double) (end_time - start_time) / CLOCKS_PER_SEC;

    printf("Sum of array elements: %d\n", sum);
    printf("Elapsed time: %lf seconds\n", elapsed_time);

    return 0;
}