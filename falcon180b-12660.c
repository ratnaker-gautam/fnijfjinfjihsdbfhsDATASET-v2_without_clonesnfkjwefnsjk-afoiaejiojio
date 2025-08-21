//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_ITERATIONS 100000000

int shared_data = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *thread_function(void *arg) {
    int i;
    for (i = 0; i < NUM_ITERATIONS; i++) {
        // Lock the mutex to ensure safe access to shared data
        pthread_mutex_lock(&mutex);

        // Increment the shared data
        shared_data++;

        // Unlock the mutex
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int i;
    struct timespec start, end;

    // Initialize the threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_function, NULL);
    }

    // Wait for all threads to finish
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Get the current time
    clock_gettime(CLOCK_MONOTONIC, &start);

    // Perform the critical section
    int result = shared_data;

    // Get the current time again
    clock_gettime(CLOCK_MONOTONIC, &end);

    // Calculate the elapsed time in nanoseconds
    long long elapsed_ns = (end.tv_sec - start.tv_sec) * 1000000000LL + (end.tv_nsec - start.tv_nsec);

    // Print the result and elapsed time
    printf("Result: %d\n", result);
    printf("Elapsed time: %lld ns\n", elapsed_ns);

    return 0;
}