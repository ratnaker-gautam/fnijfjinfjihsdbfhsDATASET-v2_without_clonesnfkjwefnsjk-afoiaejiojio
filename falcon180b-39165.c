//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 8

int arr[MAX_SIZE];

void init_array() {
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i] = i;
    }
}

void print_array() {
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void *runner(void *arg) {
    int thread_id = *(int *) arg;
    int start = thread_id * MAX_SIZE / MAX_THREADS;
    int end = (thread_id + 1) * MAX_SIZE / MAX_THREADS;

    for (int i = start; i < end; i++) {
        arr[i] *= 2;
    }

    return NULL;
}

int main() {
    int num_threads;

    printf("Enter the number of threads: ");
    scanf("%d", &num_threads);

    if (num_threads < 1 || num_threads > MAX_THREADS) {
        printf("Invalid number of threads.\n");
        return 1;
    }

    pthread_t threads[MAX_THREADS];

    init_array();
    print_array();

    struct timespec start_time, end_time;

    clock_gettime(CLOCK_MONOTONIC, &start_time);

    for (int i = 0; i < num_threads; i++) {
        int *thread_id = (int *) malloc(sizeof(int));
        *thread_id = i;
        pthread_create(&threads[i], NULL, runner, thread_id);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    clock_gettime(CLOCK_MONOTONIC, &end_time);

    double elapsed_time = (end_time.tv_sec - start_time.tv_sec) +
        (end_time.tv_nsec - start_time.tv_nsec) / 1000000000.0;

    printf("Elapsed time: %lf seconds\n", elapsed_time);

    print_array();

    return 0;
}