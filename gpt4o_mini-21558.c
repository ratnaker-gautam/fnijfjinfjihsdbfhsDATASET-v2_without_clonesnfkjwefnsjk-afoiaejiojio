//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>

#define NUM_THREADS 5
#define NUM_ELEMENTS 20

// Structure to hold parameters for each thread
typedef struct {
    int start_index;
    int end_index;
    int* output_array;
} thread_data_t;

// Thread function to calculate squares of numbers
void* calculate_squares(void* arg) {
    thread_data_t* data = (thread_data_t*)arg;

    for (int i = data->start_index; i < data->end_index; i++) {
        data->output_array[i] = i * i; // Calculating square
    }

    pthread_exit(NULL);
}

// Main function
int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];
    int output_array[NUM_ELEMENTS];
    int elements_per_thread = NUM_ELEMENTS / NUM_THREADS;

    // Create threads to calculate squares
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].start_index = i * elements_per_thread;
        thread_data[i].end_index = (i + 1) * elements_per_thread;
        thread_data[i].output_array = output_array;

        if (pthread_create(&threads[i], NULL, calculate_squares, (void*)&thread_data[i])) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return 1;
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the results
    printf("Squares of numbers from 0 to %d:\n", NUM_ELEMENTS - 1);
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        printf("%d^2 = %d\n", i, output_array[i]);
    }

    return 0;
}