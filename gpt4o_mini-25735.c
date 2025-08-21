//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000

// Shared data structure
typedef struct {
    int *array;
    long sum;
    int start_index;
    int end_index;
} ThreadData;

// Function to calculate the sum of an array segment
void* sum_array_segment(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    data->sum = 0;

    for (int i = data->start_index; i < data->end_index; i++) {
        data->sum += data->array[i];
    }

    pthread_exit(NULL);
}

// Function to fill the array with random numbers
void fill_array(int* array, size_t size) {
    for (size_t i = 0; i < size; i++) {
        array[i] = rand() % 100; // Random numbers between 0 and 99
    }
}

int main() {
    // Seed for random number generator
    srand(time(NULL));

    // Create an array and fill it with random numbers
    int *array = (int*)malloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }
    
    fill_array(array, ARRAY_SIZE);

    // Create threads and data structures
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    long total_sum = 0;

    int segment_size = ARRAY_SIZE / NUM_THREADS;

    // Start the timer
    clock_t start_time = clock();

    // Create threads to calculate sum of sections of the array
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].array = array;
        thread_data[i].start_index = i * segment_size;
        if (i == NUM_THREADS - 1) {
            thread_data[i].end_index = ARRAY_SIZE; // Last thread takes the remaining elements
        } else {
            thread_data[i].end_index = (i + 1) * segment_size;
        }

        if (pthread_create(&threads[i], NULL, sum_array_segment, &thread_data[i]) != 0) {
            fprintf(stderr, "Error creating thread\n");
            return 1;
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        total_sum += thread_data[i].sum;
    }

    // Stop the timer
    clock_t end_time = clock();
    double time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;

    printf("Total Sum: %ld\n", total_sum);
    printf("Time taken: %f seconds\n", time_taken);

    // Clean up
    free(array);

    return 0;
}