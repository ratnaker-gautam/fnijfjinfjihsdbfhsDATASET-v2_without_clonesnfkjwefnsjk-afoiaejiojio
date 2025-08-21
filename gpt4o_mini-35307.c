//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>
#include <unistd.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 100000

// Shared data structure
typedef struct {
    double *data;
    int start;
    int end;
    double result;
} thread_data_t;

// Function to calculate the square of each number in a given array section
void *calculate_square(void *arg) {
    thread_data_t *data = (thread_data_t*)arg;
    double *array = data->data;

    // Perform the calculation for the assigned portion of the array
    for (int i = data->start; i < data->end; i++) {
        array[i] = pow(array[i], 2);
    }
    
    pthread_exit(NULL);
}

// Function to print the results
void print_results(double *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("Square of %d: %.2f\n", i, array[i]);
    }
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];
    double *array;
    
    // Allocate memory for the array
    array = (double*)malloc(ARRAY_SIZE * sizeof(double));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    // Initialize the array with values from 0 to ARRAY_SIZE - 1
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = (double)i;
    }

    // Calculate the range for each thread
    int chunk_size = ARRAY_SIZE / NUM_THREADS;

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].data = array;
        thread_data[i].start = i * chunk_size;
        
        // Make sure the last thread handles the remainder
        thread_data[i].end = (i == NUM_THREADS - 1) ? ARRAY_SIZE : (i + 1) * chunk_size;

        int rc = pthread_create(&threads[i], NULL, calculate_square, (void*)&thread_data[i]);
        if (rc) {
            fprintf(stderr, "Error creating thread %d: %d\n", i, rc);
            free(array);
            return EXIT_FAILURE;
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the results
    print_results(array, 10);  // Print the first 10 squares for verification

    // Clean up
    free(array);
    return EXIT_SUCCESS;
}