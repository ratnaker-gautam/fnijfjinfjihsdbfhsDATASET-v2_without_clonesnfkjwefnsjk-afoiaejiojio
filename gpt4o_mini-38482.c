//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>

#define NUM_THREADS 4
#define NUM_ELEMENTS 1000000

// Shared data structure for the summation task
typedef struct {
    double* array;
    long start;
    long end;
    double sum;
} ThreadData;

// Function that each thread will run to calculate the sum
void* calculate_sum(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    data->sum = 0.0;

    for (long i = data->start; i < data->end; i++) {
        data->sum += data->array[i];
    }

    pthread_exit((void*) &data->sum);
}

int main() {
    double* array = (double*)malloc(sizeof(double) * NUM_ELEMENTS);
    if (!array) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    // Populate the array with random numbers
    for (long i = 0; i < NUM_ELEMENTS; i++) {
        array[i] = (double)(rand() % 1000) / 10.0; // Random double between 0 and 100
    }

    // Prepare thread data
    pthread_t threads[NUM_THREADS];
    ThreadData threadData[NUM_THREADS];
    long elements_per_thread = NUM_ELEMENTS / NUM_THREADS;

    // Create threads to calculate the sum of the array
    for (int i = 0; i < NUM_THREADS; i++) {
        threadData[i].array = array;
        threadData[i].start = i * elements_per_thread;
        threadData[i].end = (i == NUM_THREADS - 1) ? NUM_ELEMENTS : (i + 1) * elements_per_thread;
        pthread_create(&threads[i], NULL, calculate_sum, (void*)&threadData[i]);
    }

    // Collect results from threads
    double total_sum = 0.0;
    for (int i = 0; i < NUM_THREADS; i++) {
        double* thread_result;
        pthread_join(threads[i], (void**)&thread_result);
        total_sum += *thread_result;
    }

    // Cleanup
    free(array);

    // Output the final sum
    printf("Total Sum: %.2f\n", total_sum);

    return EXIT_SUCCESS;
}