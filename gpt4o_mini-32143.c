//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_THREADS 4
#define NUM_ITERATIONS 1000000

long long sum[NUM_THREADS] = {0};  // Array to hold sums from each thread

void* calculate_partial_sum(void* arg) {
    int id = *(int*)arg;
    long long local_sum = 0;

    for (long long i = id; i < NUM_ITERATIONS; i += NUM_THREADS) {
        local_sum += i;
    }

    sum[id] = local_sum;
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];
    long long total_sum = 0;

    // Start clock to measure performance
    clock_t start_time = clock();

    // Create threads to calculate partial sums
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        if (pthread_create(&threads[i], NULL, calculate_partial_sum, (void*)&thread_ids[i])) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return 1;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Combine partial sums
    for (int i = 0; i < NUM_THREADS; i++) {
        total_sum += sum[i];
    }

    // Stop clock to measure performance
    clock_t end_time = clock();
    double elapsed_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    // Display results
    printf("Total Sum: %lld\n", total_sum);
    printf("Elapsed Time: %f seconds\n", elapsed_time);

    return 0;
}