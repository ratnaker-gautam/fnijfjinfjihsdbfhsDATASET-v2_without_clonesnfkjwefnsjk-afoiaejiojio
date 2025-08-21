//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <sys/time.h>

#define NUM_THREADS 4
#define NUM_ITERATIONS 1000000

// Function to be executed by each thread
void *thread_function(void *arg) {
    int i, j, k;
    int *arr = (int *)arg;

    // Perform a series of calculations
    for (i = 0; i < NUM_ITERATIONS; i++) {
        for (j = 0; j < NUM_ITERATIONS; j++) {
            for (k = 0; k < NUM_ITERATIONS; k++) {
                arr[i * NUM_ITERATIONS + j] += k;
            }
        }
    }

    return NULL;
}

int main() {
    int i;
    int *arr;
    pthread_t threads[NUM_THREADS];
    struct timeval start, end;

    // Allocate memory for the array
    arr = malloc(sizeof(int) * NUM_ITERATIONS * NUM_ITERATIONS);
    if (arr == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }

    // Initialize the array to 0
    memset(arr, 0, sizeof(int) * NUM_ITERATIONS * NUM_ITERATIONS);

    // Get the start time
    gettimeofday(&start, NULL);

    // Create the threads
    for (i = 0; i < NUM_THREADS; i++) {
        if (pthread_create(&threads[i], NULL, thread_function, (void *)arr) != 0) {
            perror("pthread_create");
            return EXIT_FAILURE;
        }
    }

    // Wait for the threads to finish
    for (i = 0; i < NUM_THREADS; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            perror("pthread_join");
            return EXIT_FAILURE;
        }
    }

    // Get the end time
    gettimeofday(&end, NULL);

    // Calculate the elapsed time
    double elapsed_time = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1000000.0;

    // Print the elapsed time
    printf("Elapsed time: %f seconds\n", elapsed_time);

    // Free the memory allocated for the array
    free(arr);

    return EXIT_SUCCESS;
}