//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_ITERATIONS 1000000

void *thread_func(void *arg) {
    int i;
    for (i = 0; i < NUM_ITERATIONS; i++) {
        // Do some computationally expensive work
        int j;
        int sum = 0;
        for (j = 0; j < 1000000; j++) {
            sum += j;
        }
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int rc;
    struct timespec start, end;

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, thread_func, NULL);
        if (rc) {
            printf("Error creating thread: %d\n", rc);
            exit(1);
        }
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error joining thread: %d\n", rc);
            exit(1);
        }
    }

    // Measure elapsed time
    clock_gettime(CLOCK_REALTIME, &start);
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    clock_gettime(CLOCK_REALTIME, &end);

    double elapsed_time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1000000000.0;
    double throughput = NUM_ITERATIONS * NUM_THREADS / elapsed_time;

    printf("Elapsed time: %lf seconds\n", elapsed_time);
    printf("Throughput: %lf iterations/second\n", throughput);

    return 0;
}