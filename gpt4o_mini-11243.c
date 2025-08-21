//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000

int array[ARRAY_SIZE];
long long sum[NUM_THREADS] = {0};

// Function to initialize the array with random integers
void initialize_array() {
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100; // Random integers between 0 and 99
    }
}

// Thread function to compute the sum of a portion of the array
void* calculate_sum(void* arg) {
    int thread_id = *(int*)arg;
    int chunk_size = ARRAY_SIZE / NUM_THREADS;
    int start_index = thread_id * chunk_size;
    int end_index = start_index + chunk_size;

    for (int i = start_index; i < end_index; i++) {
        sum[thread_id] += array[i];
    }

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    // Initialize the array
    initialize_array();

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        if (pthread_create(&threads[i], NULL, calculate_sum, (void*)&thread_ids[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return 1;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Calculate the total sum
    long long total_sum = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        total_sum += sum[i];
    }

    // Output the result
    printf("Total sum of the array elements: %lld\n", total_sum);

    return 0;
}