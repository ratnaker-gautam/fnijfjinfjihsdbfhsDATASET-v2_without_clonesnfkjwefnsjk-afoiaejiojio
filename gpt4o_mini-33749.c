//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000

// Global array to be processed
int *data_array;

// Structure for thread arguments
typedef struct {
    int thread_id;
    int start_index;
    int end_index;
} thread_data_t;

// Function to perform some computationally intensive task on a segment of the array
void* perform_operation(void *arg) {
    thread_data_t *t_data = (thread_data_t *)arg;
    
    for (int i = t_data->start_index; i < t_data->end_index; i++) {
        // Example operation: square the value in the array
        data_array[i] = data_array[i] * data_array[i];
    }
    
    return NULL;
}

// Function to initialize the data_array
void initialize_array() {
    data_array = (int *)malloc(ARRAY_SIZE * sizeof(int));
    if (!data_array) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < ARRAY_SIZE; i++) {
        data_array[i] = i + 1; // Initializing with sequential values
    }
}

// Cleanup function to free the allocated memory
void cleanup() {
    free(data_array);
    data_array = NULL;
}

// Main function to coordinate threads and perform operations
int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];
    int chunk_size = ARRAY_SIZE / NUM_THREADS;

    // Initialize the data array
    initialize_array();

    // Create threads for parallel computation
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].start_index = i * chunk_size;
        thread_data[i].end_index = (i + 1) * chunk_size;
        pthread_create(&threads[i], NULL, perform_operation, (void *)&thread_data[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Display some results from the computed array
    printf("Squared values (first 10): \n");
    for (int i = 0; i < 10; i++) {
        printf("%d ", data_array[i]);
    }
    printf("\n");

    // Perform cleanup
    cleanup();

    return 0;
}