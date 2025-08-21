//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_THREADS 100
#define MAX_NUM_ITERATIONS 1000000
#define NUM_THREADS 4

// Function to be executed by each thread
void thread_func(int thread_id) {
    int i;
    for (i = 0; i < MAX_NUM_ITERATIONS; i++) {
        // Do some CPU-intensive calculations
        int a = i * i;
        int b = i * i * i;
        int c = i * i * i * i;
        int d = i * i * i * i * i;
        int e = i * i * i * i * i * i;
        int f = i * i * i * i * i * i * i;
        int g = i * i * i * i * i * i * i * i;
    }
}

int main() {
    int i;
    pthread_t thread_id[NUM_THREADS];
    struct timespec start_time, end_time;

    // Initialize random seed
    srand(time(NULL));

    // Create threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&thread_id[i], NULL, thread_func, (void*)i);
    }

    // Join threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(thread_id[i], NULL);
    }

    // Measure execution time
    clock_gettime(CLOCK_REALTIME, &start_time);
    thread_func(0);
    clock_gettime(CLOCK_REALTIME, &end_time);
    double elapsed_time = (end_time.tv_sec - start_time.tv_sec) * 1000.0;
    elapsed_time += (end_time.tv_nsec - start_time.tv_nsec) / 1000000.0;
    printf("Elapsed time: %.3f ms\n", elapsed_time);

    return 0;
}