//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>
#include <pthread.h>

#define ARRAY_SIZE 1000000
#define THREAD_COUNT 4

int array[ARRAY_SIZE];
long long partial_sums[THREAD_COUNT] = {0};

void* calculate_partial_sum(void* arg) {
    int thread_id = *((int*)arg);
    int start_index = thread_id * (ARRAY_SIZE / THREAD_COUNT);
    int end_index = (thread_id + 1) * (ARRAY_SIZE / THREAD_COUNT);

    for (int i = start_index; i < end_index; i++) {
        partial_sums[thread_id] += array[i];
    }

    return NULL;
}

void initialize_array() {
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;  // Random numbers between 0 and 99
    }
}

long long calculate_total_sum() {
    long long total_sum = 0;
    for (int i = 0; i < THREAD_COUNT; i++) {
        total_sum += partial_sums[i];
    }
    return total_sum;
}

int main() {
    pthread_t threads[THREAD_COUNT];
    int thread_ids[THREAD_COUNT];

    // Initialize the array with random values
    initialize_array();

    // Start timing
    clock_t start_time = clock();

    // Create threads to compute partial sums
    for (int i = 0; i < THREAD_COUNT; i++) {
        thread_ids[i] = i;
        if (pthread_create(&threads[i], NULL, calculate_partial_sum, &thread_ids[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return 1;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    // Calculate the total sum from partial sums
    long long total_sum = calculate_total_sum();

    // End timing
    clock_t end_time = clock();

    // Calculate the time taken
    double time_taken = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    // Print the results
    printf("Total sum: %lld\n", total_sum);
    printf("Time taken: %f seconds\n", time_taken);

    return 0;
}