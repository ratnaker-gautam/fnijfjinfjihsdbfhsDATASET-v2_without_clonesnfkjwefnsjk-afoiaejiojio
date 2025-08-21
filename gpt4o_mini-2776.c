//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define ARRAY_SIZE 1000
#define NUM_THREADS 4

// Global variables
int array[ARRAY_SIZE];
long long partial_sums[NUM_THREADS];
pthread_mutex_t mutex;

// Function for each thread to execute
void* calculate_partial_sum(void* arg) {
    int thread_id = *(int*)arg;
    int chunk_size = ARRAY_SIZE / NUM_THREADS;
    int start_index = thread_id * chunk_size;
    int end_index = (thread_id + 1) * chunk_size;

    // Calculate the partial sum for this segment
    long long sum = 0;
    for (int i = start_index; i < end_index; i++) {
        sum += array[i];
    }

    // Lock the mutex to update the shared partial_sums array safely
    pthread_mutex_lock(&mutex);
    partial_sums[thread_id] = sum;
    pthread_mutex_unlock(&mutex);

    return NULL;
}

// Function to initialize the array with random values
void initialize_array() {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100; // Random numbers between 0 and 99
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the array
    initialize_array();

    // Create threads
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];
    pthread_mutex_init(&mutex, NULL); // Initialize the mutex

    // Spawn threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        if (pthread_create(&threads[i], NULL, calculate_partial_sum, &thread_ids[i]) != 0) {
            perror("Failed to create thread");
            exit(EXIT_FAILURE);
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Calculate the final sum
    long long total_sum = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        total_sum += partial_sums[i];
    }

    // Display the results
    printf("Total Sum: %lld\n", total_sum);

    // Clean up
    pthread_mutex_destroy(&mutex);
    return 0;
}