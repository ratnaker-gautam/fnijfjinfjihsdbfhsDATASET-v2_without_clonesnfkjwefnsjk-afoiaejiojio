//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define ARRAY_SIZE 1000000
#define THREAD_COUNT 4

int global_array[ARRAY_SIZE];
long long partial_sums[THREAD_COUNT];

void* calculate_partial_sum(void* thread_id) {
    long thread = (long)thread_id;
    long long sum = 0;
    long start = (ARRAY_SIZE / THREAD_COUNT) * thread;
    long end = (ARRAY_SIZE / THREAD_COUNT) * (thread + 1);

    for (long i = start; i < end; i++) {
        sum += global_array[i];
    }
    partial_sums[thread] = sum;
    pthread_exit(NULL);
}

void fill_array_with_random_numbers() {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        global_array[i] = rand() % 100;
    }
}

long long compute_total_sum() {
    long long total_sum = 0;
    for (int i = 0; i < THREAD_COUNT; i++) {
        total_sum += partial_sums[i];
    }
    return total_sum;
}

int main() {
    srand(time(0));
    pthread_t threads[THREAD_COUNT];
    long long total_sum;

    fill_array_with_random_numbers();

    // Create threads to calculate partial sums
    for (long i = 0; i < THREAD_COUNT; i++) {
        pthread_create(&threads[i], NULL, calculate_partial_sum, (void*)i);
    }

    // Join threads
    for (long i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    total_sum = compute_total_sum();

    // Display results
    printf("Total sum of the array elements: %lld\n", total_sum);
    return 0;
}