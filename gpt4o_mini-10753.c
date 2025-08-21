//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>
#include <unistd.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 100

// Structure to hold thread data
typedef struct {
    int thread_id;
    double *array;
    int start_index;
    int end_index;
    double partial_sum;
} ThreadData;

// Function to perform some mathematical operation on a portion of an array
void* compute_partial_sum(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    double sum = 0.0;

    for (int i = data->start_index; i < data->end_index; i++) {
        sum += sqrt(data->array[i]);  // Example operation: square root
    }

    data->partial_sum = sum;
    printf("Thread %d: Partial sum from index %d to %d is %f\n", 
           data->thread_id, data->start_index, data->end_index, sum);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    double array[ARRAY_SIZE];
    double total_sum = 0.0;

    // Initialize the array with random values
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;  // Random values from 0 to 99
    }

    int elements_per_thread = ARRAY_SIZE / NUM_THREADS;

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].array = array;
        thread_data[i].start_index = i * elements_per_thread;
        thread_data[i].end_index = (i + 1) * elements_per_thread;

        // If it's the last thread, make sure to cover the rest of the elements
        if (i == NUM_THREADS - 1) {
            thread_data[i].end_index = ARRAY_SIZE;
        }

        pthread_create(&threads[i], NULL, compute_partial_sum, (void *)&thread_data[i]);
    }

    // Join threads and calculate the total sum
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        total_sum += thread_data[i].partial_sum;
    }

    printf("Total sum of square roots: %f\n", total_sum);
    return 0;
}