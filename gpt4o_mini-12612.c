//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

// Constants
#define MAX_THREADS 4
#define ARRAY_SIZE 1000000

// Global array to hold data and sum
int array[ARRAY_SIZE];
long long sum = 0;
pthread_mutex_t sum_mutex;

// Structure to hold thread parameters
typedef struct {
    int start_index;
    int end_index;
} ThreadParams;

// Function to compute the sum of a portion of the array
void* compute_partial_sum(void* params) {
    ThreadParams* threadParams = (ThreadParams*)params;
    long long local_sum = 0;

    for (int i = threadParams->start_index; i < threadParams->end_index; i++) {
        local_sum += array[i];
    }

    // Safely add local sum to global sum
    pthread_mutex_lock(&sum_mutex);
    sum += local_sum;
    pthread_mutex_unlock(&sum_mutex);
    
    return NULL;
}

// Function to initialize the array with random numbers
void initialize_array() {
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100; // Populate array with random numbers between 0-99
    }
}

// Main function
int main() {
    pthread_t threads[MAX_THREADS];
    ThreadParams threadParams[MAX_THREADS];
    int elements_per_thread = ARRAY_SIZE / MAX_THREADS;

    // Initialize the mutex
    pthread_mutex_init(&sum_mutex, NULL);

    // Initialize array
    initialize_array();

    // Create threads to compute the partial sum
    for (int i = 0; i < MAX_THREADS; i++) {
        threadParams[i].start_index = i * elements_per_thread;
        threadParams[i].end_index = (i + 1) * elements_per_thread;

        // Last thread handles any remaining elements
        if (i == MAX_THREADS - 1) {
            threadParams[i].end_index = ARRAY_SIZE;
        }
        
        if (pthread_create(&threads[i], NULL, compute_partial_sum, &threadParams[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return 1;
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the total sum
    printf("Total Sum: %lld\n", sum);

    // Destroy the mutex
    pthread_mutex_destroy(&sum_mutex);

    return 0;
}