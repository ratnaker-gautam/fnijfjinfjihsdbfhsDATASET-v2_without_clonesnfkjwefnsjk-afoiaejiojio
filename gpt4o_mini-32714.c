//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define ARRAY_SIZE 1000000
#define NUM_THREADS 4

int array[ARRAY_SIZE];
long long sum = 0;
pthread_mutex_t lock;

void* calculate_partial_sum(void* thread_id) {
    int id = *(int*)thread_id;
    long long partial_sum = 0;
    
    int chunk_size = ARRAY_SIZE / NUM_THREADS;
    int start_index = id * chunk_size;
    int end_index = (id == NUM_THREADS - 1) ? ARRAY_SIZE : start_index + chunk_size;

    for (int i = start_index; i < end_index; i++) {
        partial_sum += array[i];
    }

    // Locking the critical section for safe sum update
    pthread_mutex_lock(&lock);
    sum += partial_sum;
    pthread_mutex_unlock(&lock);

    return NULL;
}

void initialize_array() {
    srand(time(NULL)); // Seed for random generation
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100; // Fill with random numbers [0, 99]
    }
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    // Initialize the mutex lock
    if (pthread_mutex_init(&lock, NULL) != 0) {
        printf("Mutex initialization failed!\n");
        return 1;
    }

    // Step 1: Initialize the array with random values
    initialize_array();

    // Step 2: Create threads to calculate partial sums
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, calculate_partial_sum, (void*)&thread_ids[i]);
    }

    // Step 3: Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the result
    printf("Total Sum: %lld\n", sum);

    // Destroy the mutex lock
    pthread_mutex_destroy(&lock);

    return 0;
}