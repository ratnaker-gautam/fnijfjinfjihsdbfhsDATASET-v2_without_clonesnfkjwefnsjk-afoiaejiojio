//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define ARRAY_SIZE 100000
#define NUM_THREADS 4

// Structure to hold data for each thread
typedef struct {
    int *array;
    long start_index;
    long end_index;
    long partial_sum;
} ThreadData;

// Thread function to calculate partial sums
void *calculate_partial_sum(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    data->partial_sum = 0;

    for (long i = data->start_index; i < data->end_index; i++) {
        data->partial_sum += data->array[i];
    }
    
    return NULL;
}

int main() {
    int *array = (int *)malloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    // Initialize the array with some values
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = i + 1; // Filling with values from 1 to ARRAY_SIZE
    }

    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    long sum = 0;
    
    // Calculate the size of each chunk
    long chunk_size = ARRAY_SIZE / NUM_THREADS;

    // Create threads to calculate partial sums
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].array = array;
        thread_data[i].start_index = i * chunk_size;
        thread_data[i].end_index = (i + 1) * chunk_size;

        // Make sure we don't go out of bounds on the last thread
        if (i == NUM_THREADS - 1) {
            thread_data[i].end_index = ARRAY_SIZE;
        }

        if (pthread_create(&threads[i], NULL, calculate_partial_sum, &thread_data[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return EXIT_FAILURE;
        }
    }

    // Join threads and accumulate the results
    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            fprintf(stderr, "Error joining thread %d\n", i);
            return EXIT_FAILURE;
        }
        sum += thread_data[i].partial_sum; // Aggregate partial sums
    }

    printf("Total sum: %ld\n", sum);

    free(array);
    return EXIT_SUCCESS;
}