//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000

int data[ARRAY_SIZE];
long long partial_sums[NUM_THREADS];

void* compute_partial_sum(void* arg) {
    int thread_id = *((int*)arg);
    int chunk_size = ARRAY_SIZE / NUM_THREADS;
    int start_index = thread_id * chunk_size;
    int end_index = (thread_id + 1) * chunk_size;

    if (thread_id == NUM_THREADS - 1) {
        end_index = ARRAY_SIZE; // last thread includes the remainder
    }

    long long sum = 0;
    for (int i = start_index; i < end_index; i++) {
        sum += data[i];
    }

    partial_sums[thread_id] = sum;
    pthread_exit(NULL);
}

void initialize_data() {
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        data[i] = rand() % 100; // Fill the array with random numbers
    }
}

long long compute_total_sum() {
    long long total = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        total += partial_sums[i];
    }
    return total;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    initialize_data();

    // Start the timer
    clock_t start_time = clock();

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, compute_partial_sum, (void*)&thread_ids[i]);
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Calculate the total sum
    long long total_sum = compute_total_sum();

    // Stop the timer
    clock_t end_time = clock();

    // Calculate elapsed time in seconds
    double elapsed_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    // Output the results
    printf("Total sum: %lld\n", total_sum);
    printf("Elapsed time: %f seconds\n", elapsed_time);

    return 0;
}