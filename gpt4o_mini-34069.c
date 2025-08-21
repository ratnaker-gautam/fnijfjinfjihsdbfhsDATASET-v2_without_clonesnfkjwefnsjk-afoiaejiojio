//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000

// Global array and summation variable
int data[ARRAY_SIZE];
long long global_sum = 0;
pthread_mutex_t sum_mutex;

// Thread function to calculate part of the sum
void *partial_sum(void *arg) {
    int thread_id = *(int *)arg;
    long long local_sum = 0;
    
    // Define range for each thread
    int start = thread_id * (ARRAY_SIZE / NUM_THREADS);
    int end = start + (ARRAY_SIZE / NUM_THREADS);
    
    for (int i = start; i < end; i++) {
        local_sum += data[i];
    }

    // Locking before updating the global sum
    pthread_mutex_lock(&sum_mutex);
    global_sum += local_sum;
    pthread_mutex_unlock(&sum_mutex);
    
    pthread_exit(NULL);
}

int main() {
    // Seed random number generator
    srand(time(NULL));
    
    // Initialize array with random values
    for (int i = 0; i < ARRAY_SIZE; i++) {
        data[i] = rand() % 100; // Random numbers between 0-99
    }

    // Initialize mutex
    pthread_mutex_init(&sum_mutex, NULL);

    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];
    
    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        if (pthread_create(&threads[i], NULL, partial_sum, &thread_ids[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return 1;
        }
    }

    // Wait for threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy mutex
    pthread_mutex_destroy(&sum_mutex);

    // Print the total sum
    printf("Total sum of array elements: %lld\n", global_sum);

    return 0;
}