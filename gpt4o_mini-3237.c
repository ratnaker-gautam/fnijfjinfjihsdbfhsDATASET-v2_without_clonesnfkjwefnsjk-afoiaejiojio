//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>

#define SIZE 100000
#define NUM_THREADS 4

int array[SIZE];
long long partial_sums[NUM_THREADS];

void *calculate_partial_sum(void *arg) {
    int thread_id = *(int *)arg;
    long long local_sum = 0;
    int start = thread_id * (SIZE / NUM_THREADS);
    int end = (thread_id + 1) * (SIZE / NUM_THREADS);

    for (int i = start; i < end; i++) {
        local_sum += array[i];
    }
    
    partial_sums[thread_id] = local_sum;
    return NULL;
}

void initialize_array() {
    for (int i = 0; i < SIZE; i++) {
        array[i] = rand() % 100; // Random values between 0 and 99
    }
}

int main() {
    srand(time(NULL));
    initialize_array();

    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, calculate_partial_sum, &thread_ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    long long total_sum = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        total_sum += partial_sums[i];
    }

    printf("Total Sum: %lld\n", total_sum);
    return 0;
}