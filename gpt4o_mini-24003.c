//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define SIZE 1000000
#define NUM_THREADS 4

int array[SIZE];
long long results[NUM_THREADS]; // To store results from each thread

void *sum_array(void *arg) {
    int thread_id = *((int *)arg);
    long long sum = 0;
    int chunk_size = SIZE / NUM_THREADS;
    int start_index = thread_id * chunk_size;
    int end_index = (thread_id + 1) * chunk_size;

    for (int i = start_index; i < end_index; i++) {
        sum += array[i];
    }

    results[thread_id] = sum;
    pthread_exit(NULL);
}

void fill_array() {
    for (int i = 0; i < SIZE; i++) {
        array[i] = rand() % 100;  // Random values between 0 and 99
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
    srand(time(NULL));  // Seed for random number generation
    fill_array();

    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    // Creating threads to calculate partial sums
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        if (pthread_create(&threads[i], NULL, sum_array, (void *)&thread_ids[i])) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return 1;
        }
    }

    // Joining threads to ensure all threads finish executing
    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_join(threads[i], NULL)) {
            fprintf(stderr, "Error joining thread %d\n", i);
            return 2;
        }
    }

    long long total_sum = calculate_total_sum();
    printf("Total sum of array elements: %lld\n", total_sum);

    return 0;
}