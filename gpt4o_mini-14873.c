//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <pthread.h>

#define ARRAY_SIZE 1000000
#define NUM_THREADS 4

int global_array[ARRAY_SIZE];
long long sum = 0;
pthread_mutex_t sum_mutex;

void* compute_sum(void* arg) {
    int thread_id = *(int*)arg;
    long long local_sum = 0;

    // Defining the range for each thread
    int start = thread_id * (ARRAY_SIZE / NUM_THREADS);
    int end = (thread_id + 1) * (ARRAY_SIZE / NUM_THREADS);

    for (int i = start; i < end; ++i) {
        local_sum += global_array[i];
    }

    // Lock the mutex before updating the global sum
    pthread_mutex_lock(&sum_mutex);
    sum += local_sum;
    pthread_mutex_unlock(&sum_mutex);

    return NULL;
}

void initialize_array() {
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; ++i) {
        global_array[i] = rand() % 100; // random numbers between 0 and 99
    }
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    // Initialize mutex
    pthread_mutex_init(&sum_mutex, NULL);

    // Initialize the array with random values
    initialize_array();

    // Record start time
    clock_t start_time = clock();

    // Create threads to compute sum
    for (int i = 0; i < NUM_THREADS; ++i) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, compute_sum, (void*)&thread_ids[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; ++i) {
        pthread_join(threads[i], NULL);
    }

    // Record end time
    clock_t end_time = clock();

    // Destroy the mutex
    pthread_mutex_destroy(&sum_mutex);

    // Calculate time taken
    double time_taken = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    printf("Calculated Sum: %lld\n", sum);
    printf("Time taken: %f seconds\n", time_taken);

    return 0;
}