//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define ARRAY_SIZE 1000000
#define NUM_THREADS 4

int array[ARRAY_SIZE];
long long sum = 0; // This will hold the final sum
pthread_mutex_t sum_mutex; // Mutex for synchronizing access to the sum variable

// Structure for passing data to threads
typedef struct {
    int start_idx;
    int end_idx;
} thread_data;

// Thread function to compute partial sum
void* compute_partial_sum(void* arg) {
    thread_data* data = (thread_data*)arg;
    long long partial_sum = 0;

    for (int i = data->start_idx; i < data->end_idx; i++) {
        partial_sum += array[i];
    }

    // Lock the mutex before modifying the shared variable
    pthread_mutex_lock(&sum_mutex);
    sum += partial_sum;
    pthread_mutex_unlock(&sum_mutex);
    
    return NULL;
}

// Function to initialize the array with random numbers
void initialize_array() {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100; // Random numbers between 0 and 99
    }
}

// Main function
int main() {
    srand(time(NULL)); // Seed for random number generation
    initialize_array();

    pthread_t threads[NUM_THREADS];
    thread_data thread_args[NUM_THREADS];

    // Initialize the mutex
    if (pthread_mutex_init(&sum_mutex, NULL) != 0) {
        fprintf(stderr, "Failed to initialize mutex\n");
        return EXIT_FAILURE;
    }

    // Divide the workload among threads
    int block_size = ARRAY_SIZE / NUM_THREADS;

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_args[i].start_idx = i * block_size;
        thread_args[i].end_idx = (i == NUM_THREADS - 1) ? ARRAY_SIZE : (i + 1) * block_size;
        
        // Create threads
        if (pthread_create(&threads[i], NULL, compute_partial_sum, &thread_args[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return EXIT_FAILURE;
        }
    }

    // Wait for all threads to complete their execution
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the mutex
    pthread_mutex_destroy(&sum_mutex);

    // Display the total sum
    printf("Total sum of array elements: %lld\n", sum);

    // Optionally, you could verify by calculating sum in a single-threaded context
    long long single_threaded_sum = 0;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        single_threaded_sum += array[i];
    }

    // Validate the result
    if (sum == single_threaded_sum) {
        printf("Verified: The calculated sum is correct!\n");
    } else {
        printf("Error: The calculated sum does not match the single-threaded sum!\n");
    }

    return EXIT_SUCCESS;
}