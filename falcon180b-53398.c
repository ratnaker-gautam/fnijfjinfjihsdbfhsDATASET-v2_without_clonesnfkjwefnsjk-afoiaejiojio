//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4

// Function to be executed by each thread
void *runner(void *param) {
    int thread_id = *(int *) param;
    int count = 0;

    while (count < 1000000) {
        count++;
    }

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS] = {0, 1, 2, 3};
    int rc;
    struct timespec start, end;

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, runner, &thread_ids[i]);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    // Wait for threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Get time
    clock_gettime(CLOCK_REALTIME, &start);

    // Run benchmark
    for (int i = 0; i < NUM_THREADS; i++) {
        runner(&thread_ids[i]);
    }

    // Get time
    clock_gettime(CLOCK_REALTIME, &end);

    // Calculate elapsed time
    double elapsed_time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1000000000.0;

    // Print results
    printf("Elapsed time: %.9f seconds\n", elapsed_time);

    return 0;
}