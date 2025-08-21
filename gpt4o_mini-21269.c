//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>

#define ARRAY_SIZE 1000000
#define NUM_THREADS 4

int data[ARRAY_SIZE];
long long prefix_sums[ARRAY_SIZE];
pthread_mutex_t mutex;

void* calculate_prefix_sum(void* arg) {
    int thread_id = *((int*)arg);
    long long local_sum = 0;
    for (int i = thread_id; i < ARRAY_SIZE; i += NUM_THREADS) {
        local_sum += data[i];
        prefix_sums[i] = local_sum;
    }
    return NULL;
}

void fill_data_array() {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        data[i] = rand() % 100;  // Fill with random numbers (0-99)
    }
}

void print_prefix_sums(int start, int end) {
    for (int i = start; i < end; i++) {
        printf("Prefix sum[%d] = %lld\n", i, prefix_sums[i]);
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    fill_data_array(); // Fill the data array

    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    // Create threads to calculate prefix sums
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;  // Assign thread id
        pthread_create(&threads[i], NULL, calculate_prefix_sum, &thread_ids[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print a small portion of prefix sums to verify correctness
    printf("Displaying prefix sums for the first 10 elements:\n");
    print_prefix_sums(0, 10);

    // Calculate and display the total sum using the last element of the prefix sums
    long long total_sum = prefix_sums[ARRAY_SIZE - 1];
    printf("Total sum of the array is: %lld\n", total_sum);

    return 0;
}