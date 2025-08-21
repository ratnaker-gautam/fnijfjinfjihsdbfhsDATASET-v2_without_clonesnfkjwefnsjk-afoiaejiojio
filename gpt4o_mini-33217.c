//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000
#define CHUNK_SIZE (ARRAY_SIZE / NUM_THREADS)

// Array to be processed by multiple threads
int array[ARRAY_SIZE];

// Structure to hold arguments for each thread
typedef struct {
    int thread_id;
    int *array;
    int start_index;
    int end_index;
} thread_data;

// Function to calculate the sum of a portion of the array
void* compute_sum(void* arg) {
    thread_data *data = (thread_data*) arg;
    long sum = 0;

    for (int i = data->start_index; i < data->end_index; i++) {
        sum += data->array[i];
    }

    printf("Thread %d: Partial sum = %ld\n", data->thread_id, sum);
    return (void*) sum;
}

// Function to initialize the array with random values
void initialize_array(int *array, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
}

// Function to benchmark the multi-threaded sum computation
void benchmark() {
    pthread_t threads[NUM_THREADS];
    thread_data thread_args[NUM_THREADS];
    int rc;
    long total_sum = 0;

    // Initialize the array
    initialize_array(array, ARRAY_SIZE);

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_args[i].thread_id = i;
        thread_args[i].array = array;
        thread_args[i].start_index = i * CHUNK_SIZE;
        thread_args[i].end_index = (i + 1) * CHUNK_SIZE;

        rc = pthread_create(&threads[i], NULL, compute_sum, (void*) &thread_args[i]);
        if (rc) {
            fprintf(stderr, "Error creating thread %d\n", i);
            exit(EXIT_FAILURE);
        }
    }

    // Join threads and accumulate the partial sums
    for (int i = 0; i < NUM_THREADS; i++) {
        long sum;
        rc = pthread_join(threads[i], (void**) &sum);
        if (rc) {
            fprintf(stderr, "Error joining thread %d\n", i);
            exit(EXIT_FAILURE);
        }
        total_sum += sum;
    }

    printf("Total sum = %ld\n", total_sum);
}

int main() {
    struct timespec start, end;

    clock_gettime(CLOCK_MONOTONIC, &start);  // Start time measurement
    benchmark();                             // Perform the benchmark
    clock_gettime(CLOCK_MONOTONIC, &end);    // End time measurement

    double time_taken = (end.tv_sec - start.tv_sec) + 
                        (end.tv_nsec - start.tv_nsec) / 1e9;
    printf("Time taken for multi-threaded sum: %.6f seconds\n", time_taken);

    return 0;
}