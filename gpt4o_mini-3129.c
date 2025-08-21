//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000

typedef struct {
    int thread_id;
    int *array;
    long sum;
    int start_index;
    int chunk_size;
} thread_data_t;

// Function to compute the sum of a portion of the array
void* thread_sum(void* arg) {
    thread_data_t* data = (thread_data_t*)arg;
    int start = data->start_index;
    int end = start + data->chunk_size;
    long local_sum = 0;

    for (int i = start; i < end; i++) {
        local_sum += data->array[i];
    }

    data->sum = local_sum;
    pthread_exit(NULL);
}

// Function to initialize the array with random values
void init_array(int *array, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;  // Random values between 0 and 99
    }
}

// Function to calculate the total sum using multiple threads
long parallel_sum(int *array, int size) {
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];
    long total_sum = 0;
    int chunk_size = size / NUM_THREADS;

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].array = array;
        thread_data[i].sum = 0;
        thread_data[i].start_index = i * chunk_size;
        thread_data[i].chunk_size = (i == NUM_THREADS - 1) ? chunk_size + (size % NUM_THREADS) : chunk_size; // Handle last chunk

        if (pthread_create(&threads[i], NULL, thread_sum, (void*)&thread_data[i])) {
            fprintf(stderr, "Error creating thread %d\n", i);
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        total_sum += thread_data[i].sum; // Aggregate the results from each thread
    }

    return total_sum;
}

int main() {
    int *array = malloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    init_array(array, ARRAY_SIZE);
    
    clock_t start_time = clock();
    long total_sum = parallel_sum(array, ARRAY_SIZE);
    clock_t end_time = clock();

    printf("Sum of array elements: %ld\n", total_sum);
    printf("Time taken: %lf seconds\n", (double)(end_time - start_time) / CLOCKS_PER_SEC);

    free(array);
    return EXIT_SUCCESS;
}