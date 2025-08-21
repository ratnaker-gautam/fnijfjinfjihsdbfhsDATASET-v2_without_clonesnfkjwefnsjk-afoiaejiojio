//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <string.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000

int global_array[ARRAY_SIZE];
long long results[NUM_THREADS];

void *sum_array_segment(void *arg) {
    int thread_id = *(int *)arg;
    long long sum = 0;
    int segment_size = ARRAY_SIZE / NUM_THREADS;
    int start_index = thread_id * segment_size;
    int end_index = (thread_id + 1) * segment_size;

    for (int i = start_index; i < end_index; i++) {
        sum += global_array[i];
    }

    results[thread_id] = sum;
    pthread_exit(NULL);
}

void initialize_array() {
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        global_array[i] = rand() % 100; // Initialize with random numbers
    }
}

long long calculate_total_sum() {
    long long total_sum = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        total_sum += results[i];
    }
    return total_sum;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];
    long long total_sum;

    // Step 1: Initialize the array with random values
    initialize_array();

    // Step 2: Create threads to sum segments of the array
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        if (pthread_create(&threads[i], NULL, sum_array_segment, (void *)&thread_ids[i])) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return 1;
        }
    }

    // Step 3: Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_join(threads[i], NULL)) {
            fprintf(stderr, "Error joining thread %d\n", i);
            return 2;
        }
    }

    // Step 4: Calculate the final total sum
    total_sum = calculate_total_sum();

    // Step 5: Output the result
    printf("The total sum of the array is: %lld\n", total_sum);

    return 0;
}