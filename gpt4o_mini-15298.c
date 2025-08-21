//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <math.h>

#define ARRAY_SIZE 1000000
#define NUM_THREADS 4

typedef struct {
    double *array;
    double sum;
    int start;
    int end;
} ThreadData;

void* calculate_partial_sum(void* arg) {
    ThreadData *data = (ThreadData*)arg;
    double sum = 0.0;

    for (int i = data->start; i < data->end; i++) {
        sum += data->array[i];
    }

    data->sum = sum;
    pthread_exit(NULL);
}

int main() {
    double *array = (double*)malloc(sizeof(double) * ARRAY_SIZE);
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    // Initialize the random number generator
    srand(time(NULL));

    // Fill the array with random double values
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = (double)rand() / RAND_MAX;
    }

    // Create threads
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    int chunk_size = ARRAY_SIZE / NUM_THREADS;
    
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].array = array;
        thread_data[i].sum = 0.0;
        thread_data[i].start = i * chunk_size;
        thread_data[i].end = (i == NUM_THREADS - 1) ? ARRAY_SIZE : (i + 1) * chunk_size;
        
        if (pthread_create(&threads[i], NULL, calculate_partial_sum, (void*)&thread_data[i])) {
            fprintf(stderr, "Error creating thread %d\n", i);
            free(array);
            return EXIT_FAILURE;
        }
    }

    // Wait for all threads to finish
    double total_sum = 0.0;
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        total_sum += thread_data[i].sum;
    }

    // Calculate the average
    double average = total_sum / ARRAY_SIZE;

    // Print the average
    printf("The average of the array is: %f\n", average);

    // Clean up
    free(array);
    return EXIT_SUCCESS;
}