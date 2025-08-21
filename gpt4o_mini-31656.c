//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <pthread.h>

#define MAX_ELEMENTS 100000
#define NUM_THREADS 4

int array[MAX_ELEMENTS];
long long sum = 0;
pthread_mutex_t sum_mutex;

void* calculate_sum(void* arg) {
    int thread_id = *((int*)arg);
    long long local_sum = 0;

    // Define range for each thread
    int elements_per_thread = MAX_ELEMENTS / NUM_THREADS;
    int start = thread_id * elements_per_thread;
    int end = (thread_id + 1) * elements_per_thread;

    for (int i = start; i < end; i++) {
        local_sum += array[i];
    }

    // Lock mutex before updating global sum
    pthread_mutex_lock(&sum_mutex);
    sum += local_sum;
    pthread_mutex_unlock(&sum_mutex);

    return NULL;
}

void initialize_array() {
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        array[i] = rand() % 100; // random numbers between 0 and 99
    }
}

int main() {
    srand(time(NULL));
    
    // Initialize the sum mutex
    pthread_mutex_init(&sum_mutex, NULL);

    // Initialize array with random values
    initialize_array();

    // Create threads
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    clock_t start_time = clock();

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, calculate_sum, (void*)&thread_ids[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    clock_t end_time = clock();
    
    // Print the results
    double time_spent = (double)(end_time - start_time) / CLOCKS_PER_SEC;
    printf("Sum of array elements: %lld\n", sum);
    printf("Time taken: %.6f seconds\n", time_spent);

    // Destroy the mutex
    pthread_mutex_destroy(&sum_mutex);

    return 0;
}