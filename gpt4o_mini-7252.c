//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define ARRAY_SIZE 1000000
#define NUM_THREADS 4

typedef struct {
    int *array;
    long start_index;
    long end_index;
    long sum;
} ThreadData;

void *compute_sum(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    data->sum = 0;
    for (long i = data->start_index; i < data->end_index; i++) {
        data->sum += data->array[i];
    }
    return NULL;
}

int main() {
    int *array = malloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return EXIT_FAILURE;
    }

    // Initialize random number generator
    srand(time(NULL));

    // Fill the array with random integers
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100; // Random numbers between 0 and 99
    }

    // Create threads
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    long segment_size = ARRAY_SIZE / NUM_THREADS;

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].array = array;
        thread_data[i].start_index = i * segment_size;
        thread_data[i].end_index = (i + 1) * segment_size;
        if (i == NUM_THREADS - 1) {
            thread_data[i].end_index = ARRAY_SIZE; // Handle last segment
        }
        pthread_create(&threads[i], NULL, compute_sum, &thread_data[i]);
    }

    // Join threads and accumulate sums
    long total_sum = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        total_sum += thread_data[i].sum;
    }

    printf("Total sum of array elements: %ld\n", total_sum);

    // Clean up
    free(array);

    return EXIT_SUCCESS;
}