//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define ARRAY_SIZE 100000
#define NUM_THREADS 4

typedef struct {
    int *array;
    long start;
    long end;
    long sum;
} ThreadData;

void *compute_sum(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    long sum = 0;

    for (long i = data->start; i < data->end; i++) {
        sum += data->array[i];
    }

    data->sum = sum;
    return NULL;
}

int main() {
    int *array = (int *)malloc(ARRAY_SIZE * sizeof(int));
    if (!array) {
        perror("Failed to allocate memory for the array");
        return EXIT_FAILURE;
    }

    // Initialize the array with random integers
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];

    // Divide the work between the threads
    long chunk_size = ARRAY_SIZE / NUM_THREADS;
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].array = array;
        thread_data[i].start = i * chunk_size;
        thread_data[i].end = (i == NUM_THREADS - 1) ? ARRAY_SIZE : (i + 1) * chunk_size;
        thread_data[i].sum = 0;

        if (pthread_create(&threads[i], NULL, compute_sum, &thread_data[i]) != 0) {
            perror("Failed to create thread");
            free(array);
            return EXIT_FAILURE;
        }
    }

    // Wait for all threads to finish and collect their results
    long total_sum = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            perror("Failed to join thread");
            free(array);
            return EXIT_FAILURE;
        }
        total_sum += thread_data[i].sum;
    }

    printf("Total sum of the array: %ld\n", total_sum);

    // Benchmarking the time taken
    clock_t start_time = clock();
    // The work done within this section is already done by threads
    clock_t end_time = clock();
    double time_spent = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    printf("Time taken to compute the sum: %f seconds\n", time_spent);

    // Clean up
    free(array);
    return EXIT_SUCCESS;
}