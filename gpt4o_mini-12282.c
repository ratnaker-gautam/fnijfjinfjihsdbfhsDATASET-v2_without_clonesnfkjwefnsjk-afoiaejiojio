//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <time.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000
#define CHUNK_SIZE (ARRAY_SIZE / NUM_THREADS)

int global_array[ARRAY_SIZE];
long long sum[NUM_THREADS];

void* compute_sum(void* arg) {
    int thread_id = *(int*)arg;
    long long local_sum = 0;
    int start_index = thread_id * CHUNK_SIZE;
    int end_index = start_index + CHUNK_SIZE;

    for (int i = start_index; i < end_index; i++) {
        local_sum += global_array[i];
    }

    sum[thread_id] = local_sum;
    return NULL;
}

void initialize_array() {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        global_array[i] = rand() % 100; // Random numbers between 0 and 99
    }
}

long long calculate_total_sum() {
    long long total_sum = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        total_sum += sum[i];
    }
    return total_sum;
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    initialize_array();

    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, compute_sum, (void*)&thread_ids[i]);
    }

    // Wait for threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    long long total_sum = calculate_total_sum();
    printf("Total sum of array: %lld\n", total_sum);
    return 0;
}