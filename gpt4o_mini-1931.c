//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define ARRAY_SIZE 1000000
#define NUM_THREADS 4

int array[ARRAY_SIZE];
long long results[NUM_THREADS];

void* calculate_sum(void* arg) {
    int thread_id = *(int*)arg;
    long long sum = 0;
    int chunk_size = ARRAY_SIZE / NUM_THREADS;
    int start_index = thread_id * chunk_size;
    int end_index = (thread_id == NUM_THREADS - 1) ? ARRAY_SIZE : start_index + chunk_size;

    for (int i = start_index; i < end_index; i++) {
        sum += array[i];
    }

    results[thread_id] = sum;
    return NULL;
}

int main() {
    // Seed random number generator
    srand(time(NULL));

    // Fill the array with random integers
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 1000; // Random integers between 0 and 999
    }

    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    // Start timer
    clock_t start_time = clock();
    
    // Creating threads for parallel summation
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, calculate_sum, &thread_ids[i]);
    }

    // Joining threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Calculate total sum
    long long total_sum = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        total_sum += results[i];
    }

    // Stop timer
    clock_t end_time = clock();
    double time_taken = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    // Print results
    printf("Total Sum: %lld\n", total_sum);
    printf("Time taken for parallel summation: %f seconds\n", time_taken);

    return 0;
}