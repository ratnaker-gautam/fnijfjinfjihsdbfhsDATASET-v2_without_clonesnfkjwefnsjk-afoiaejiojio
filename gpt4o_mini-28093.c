//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define ARRAY_SIZE 1000000
#define NUM_THREADS 4

int global_array[ARRAY_SIZE];
long long partial_sums[NUM_THREADS];

void *calculate_partial_sum(void *threadid) {
    long tid = (long) threadid;
    long start_index = (ARRAY_SIZE / NUM_THREADS) * tid;
    long end_index = (ARRAY_SIZE / NUM_THREADS) * (tid + 1);
    long long sum = 0;

    for (long i = start_index; i < end_index; i++) {
        sum += global_array[i];
    }
    
    partial_sums[tid] = sum;
    pthread_exit(NULL);
}

void initialize_array() {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        global_array[i] = rand() % 100; // Random values from 0 to 99
    }
}

int main() {
    srand(time(NULL));
    initialize_array();

    pthread_t threads[NUM_THREADS];
    for (long t = 0; t < NUM_THREADS; t++) {
        if (pthread_create(&threads[t], NULL, calculate_partial_sum, (void *)t) != 0) {
            fprintf(stderr, "Error creating thread %ld\n", t);
            return 1;
        }
    }

    for (long t = 0; t < NUM_THREADS; t++) {
        pthread_join(threads[t], NULL);
    }

    long long total_sum = 0;
    for (long t = 0; t < NUM_THREADS; t++) {
        total_sum += partial_sums[t];
    }

    printf("Total Sum: %lld\n", total_sum);
    return 0;
}