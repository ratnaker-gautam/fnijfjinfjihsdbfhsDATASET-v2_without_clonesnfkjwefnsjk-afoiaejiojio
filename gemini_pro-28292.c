//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <unistd.h>

// Define the maximum number of threads that can be created.
#define MAX_THREADS 10

// Define the data structure that will be used to store the results of the calculations.
typedef struct {
    int result;
    bool is_ready;
} calculation_result_t;

// Define the function that will be executed by each thread.
void *calculate_result(void *arg) {
    // Get the calculation result structure.
    calculation_result_t *result = (calculation_result_t *)arg;

    // Calculate the result.
    result->result = (rand() % 100) + 1;

    // Set the is_ready flag to true to indicate that the result is ready.
    result->is_ready = true;

    // Return NULL to indicate that the thread has finished executing.
    return NULL;
}

// Define the main function.
int main() {
    // Create an array of calculation result structures.
    calculation_result_t results[MAX_THREADS];

    // Create an array of threads.
    pthread_t threads[MAX_THREADS];

    // Create the threads.
    for (int i = 0; i < MAX_THREADS; i++) {
        if (pthread_create(&threads[i], NULL, calculate_result, &results[i]) != 0) {
            perror("pthread_create");
            return EXIT_FAILURE;
        }
    }

    // Wait for the threads to finish executing.
    for (int i = 0; i < MAX_THREADS; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            perror("pthread_join");
            return EXIT_FAILURE;
        }
    }

    // Print the results.
    for (int i = 0; i < MAX_THREADS; i++) {
        printf("Result %d: %d\n", i + 1, results[i].result);
    }

    return EXIT_SUCCESS;
}