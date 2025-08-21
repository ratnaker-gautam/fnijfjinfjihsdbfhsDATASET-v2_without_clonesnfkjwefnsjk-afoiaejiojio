//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 4

int arr[MAX_SIZE];
int sum = 0;

void* thread_func(void* arg) {
    int start = *(int*) arg;
    int end = start + MAX_SIZE / MAX_THREADS;
    int i;

    for (i = start; i < end; i++) {
        arr[i] = i * 2;
    }

    return NULL;
}

int main() {
    int i, num_threads;
    pthread_t threads[MAX_THREADS];
    void* status;
    struct timespec start_time, end_time;

    srand(time(NULL));

    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    printf("Initial sum: %d\n", sum);

    clock_gettime(CLOCK_REALTIME, &start_time);

    num_threads = MAX_THREADS;
    for (i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void*) &i);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], &status);
    }

    clock_gettime(CLOCK_REALTIME, &end_time);
    double elapsed_time = (end_time.tv_sec - start_time.tv_sec) + (end_time.tv_nsec - start_time.tv_nsec) / 1000000000.0;

    printf("Final sum: %d\n", sum);
    printf("Elapsed time: %lf seconds\n", elapsed_time);

    return 0;
}