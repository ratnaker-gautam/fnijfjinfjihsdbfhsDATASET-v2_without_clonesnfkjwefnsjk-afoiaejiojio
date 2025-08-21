//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000

typedef struct {
    float *array;
    long start;
    long end;
} thread_data_t;

void *calculate_sum(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;
    float *array = data->array;
    long start = data->start;
    long end = data->end;
    float *result = malloc(sizeof(float));
    *result = 0.0;

    for (long i = start; i < end; i++) {
        *result += array[i];
    }

    pthread_exit((void *)result);
}

int main() {
    float *array = (float *)malloc(ARRAY_SIZE * sizeof(float));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return EXIT_FAILURE;
    }

    // Initialize random seed
    srand(time(NULL));

    // Fill the array with random floats
    for (long i = 0; i < ARRAY_SIZE; i++) {
        array[i] = (float)rand() / (float)(RAND_MAX / 100);
    }

    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];
    long segment_size = ARRAY_SIZE / NUM_THREADS;

    // Creating threads to perform sum calculations
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].array = array;
        thread_data[i].start = i * segment_size;
        thread_data[i].end = (i == NUM_THREADS - 1) ? ARRAY_SIZE : (i + 1) * segment_size;

        // Create thread
        if (pthread_create(&threads[i], NULL, calculate_sum, (void *)&thread_data[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            free(array);
            return EXIT_FAILURE;
        }
    }

    float total_sum = 0.0;
    for (int i = 0; i < NUM_THREADS; i++) {
        float *partial_sum;
        // Wait for thread to join and get the result
        if (pthread_join(threads[i], (void **)&partial_sum) != 0) {
            fprintf(stderr, "Error joining thread %d\n", i);
            free(array);
            return EXIT_FAILURE;
        }
        total_sum += *partial_sum; // accumulate total sum
        free(partial_sum); // free the allocated result
    }

    printf("Total Sum of Array: %.2f\n", total_sum);

    // Clean up
    free(array);
    return EXIT_SUCCESS;
}