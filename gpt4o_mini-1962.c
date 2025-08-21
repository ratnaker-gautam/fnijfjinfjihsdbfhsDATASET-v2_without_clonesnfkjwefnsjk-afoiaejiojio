//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define ARRAY_SIZE 1000000
#define NUM_THREADS 4

int array[ARRAY_SIZE];
long long results[NUM_THREADS];

void *compute_sum(void *threadid) {
    long tid = (long)threadid;
    long long sum = 0;
    int start = (ARRAY_SIZE / NUM_THREADS) * tid;
    int end = (ARRAY_SIZE / NUM_THREADS) * (tid + 1);

    for (int i = start; i < end; i++) {
        sum += array[i];
    }
    
    results[tid] = sum;
    pthread_exit(NULL);
}

int main() {
    srand(time(NULL));

    // Initialize the array with random numbers
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100; // Random numbers between 0 and 99
    }

    pthread_t threads[NUM_THREADS];

    // Create threads to compute the sum
    for (long i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, compute_sum, (void *)i);
    }

    // Join threads and accumulate results
    long long total_sum = 0;
    for (long i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        total_sum += results[i];
    }

    printf("The total sum of the array is: %lld\n", total_sum);
    return 0;
}