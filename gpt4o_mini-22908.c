//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000

typedef struct {
    int *array;
    long start;
    long end;
    long sum;
} ThreadData;

void* calculate_sum(void* arg) {
    ThreadData *data = (ThreadData*)arg;
    data->sum = 0;
    
    for (long i = data->start; i < data->end; i++) {
        data->sum += data->array[i];
    }
    
    pthread_exit(NULL);
}

int main() {
    srand(time(NULL));
    
    // Allocate memory for the large array
    int *data_array = (int*)malloc(ARRAY_SIZE * sizeof(int));
    if (data_array == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return EXIT_FAILURE;
    }
    
    // Initialize the array with random integers
    for (int i = 0; i < ARRAY_SIZE; i++) {
        data_array[i] = rand() % 100; // Random integers between 0 and 99
    }

    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    long segment_size = ARRAY_SIZE / NUM_THREADS;

    // Create threads to calculate the sum
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].array = data_array;
        thread_data[i].start = i * segment_size;
        thread_data[i].end = (i == NUM_THREADS - 1) ? ARRAY_SIZE : (i + 1) * segment_size;
        
        if (pthread_create(&threads[i], NULL, calculate_sum, (void*)&thread_data[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return EXIT_FAILURE;
        }
    }

    long total_sum = 0;

    // Join threads and accumulate results
    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            fprintf(stderr, "Error joining thread %d\n", i);
            return EXIT_FAILURE;
        }
        total_sum += thread_data[i].sum;
    }

    // Print the result
    printf("Total sum of array elements: %ld\n", total_sum);

    // Clean up
    free(data_array);
    
    return EXIT_SUCCESS;
}