//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000

typedef struct {
    int* array;
    long start;
    long end;
    long sum; // To hold the computed sum for this segment
} ThreadData;

void* calculate_sum(void* arg) {
    ThreadData* data = (ThreadData*) arg;
    long local_sum = 0;

    for (long i = data->start; i < data->end; i++) {
        local_sum += data->array[i];
    }

    data->sum = local_sum; // Assign the calculated sum to the structure
    pthread_exit(NULL);
}

int main() {
    int* array = (int*) malloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    // Initialize array with random numbers
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100; // Random numbers between 0 and 99
    }

    pthread_t threads[NUM_THREADS];
    ThreadData threadData[NUM_THREADS];
    long segment_size = ARRAY_SIZE / NUM_THREADS;

    // Create threads to calculate partial sums
    for (int i = 0; i < NUM_THREADS; i++) {
        threadData[i].array = array;
        threadData[i].start = i * segment_size;
        threadData[i].end = (i + 1) * segment_size;
        threadData[i].sum = 0; // Initialize sum

        if (i == NUM_THREADS - 1) {
            threadData[i].end = ARRAY_SIZE; // Ensure last thread covers remaining elements
        }

        if (pthread_create(&threads[i], NULL, calculate_sum, (void*)&threadData[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            free(array);
            return EXIT_FAILURE;
        }
    }

    long total_sum = 0;

    // Join threads and collect results
    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            fprintf(stderr, "Error joining thread %d\n", i);
            free(array);
            return EXIT_FAILURE;
        }
        total_sum += threadData[i].sum; // Accumulate total sum
    }

    printf("Total sum of array elements: %ld\n", total_sum);

    free(array);
    return EXIT_SUCCESS;
}