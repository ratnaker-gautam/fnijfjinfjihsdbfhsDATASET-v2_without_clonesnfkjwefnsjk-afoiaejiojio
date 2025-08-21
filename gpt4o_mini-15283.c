//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000

// Structure to hold data for each thread
typedef struct {
    int *array;
    int start_index;
    int end_index;
    long long sum; // Thread-specific sum
} ThreadData;

// Function executed by each thread to calculate sum of a sub-array
void *calculate_sum(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    long long local_sum = 0;

    for (int i = data->start_index; i < data->end_index; i++) {
        local_sum += data->array[i];
    }

    data->sum = local_sum; // Store the result in the data structure
    pthread_exit(0);
}

int main() {
    int *array = NULL;
    long long total_sum = 0;
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    clock_t start_time, end_time;

    // Allocate memory for array
    array = (int *)malloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        return EXIT_FAILURE;
    }

    // Initialize the array with random numbers and display first 10 for verification
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100; // Random numbers between 0 and 99
        if (i < 10) {
            printf("%d ", array[i]); // Print the first 10 numbers
        }
    }
    printf("\n");

    // Record the start time
    start_time = clock();

    // Create and execute threads
    int segment_size = ARRAY_SIZE / NUM_THREADS;

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].array = array;
        thread_data[i].start_index = i * segment_size;
        thread_data[i].end_index = (i + 1) * segment_size;
        thread_data[i].sum = 0;

        if (pthread_create(&threads[i], NULL, calculate_sum, (void *)&thread_data[i])) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return EXIT_FAILURE;
        }
    }

    // Join threads and calculate the total sum
    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_join(threads[i], NULL)) {
            fprintf(stderr, "Error joining thread %d\n", i);
            return EXIT_FAILURE;
        }
        total_sum += thread_data[i].sum; // Add each thread's sum to the total sum
    }

    // Record the end time
    end_time = clock();
    double time_taken = (double)(end_time - start_time) / CLOCKS_PER_SEC; // Calculate time taken

    // Output the total sum and time taken
    printf("Total Sum: %lld\n", total_sum);
    printf("Time taken: %.5f seconds\n", time_taken);

    // Free allocated memory
    free(array);
    return EXIT_SUCCESS;
}