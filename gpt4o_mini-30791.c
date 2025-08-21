//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define ARRAY_SIZE 1000     // size of the array
#define NUM_THREADS 4       // number of threads

// Global array and sum
int array[ARRAY_SIZE];
long long sum = 0;           // shared sum
pthread_mutex_t sum_mutex;   // mutex for synchronizing access to sum

// Structure to hold thread data
typedef struct {
    int start_index;          // starting index for the thread
    int end_index;            // ending index for the thread
} ThreadData;

// Function for each thread to execute
void* calculate_partial_sum(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    long long local_sum = 0;  // local sum for the thread

    // Calculate the sum for the assigned portion of the array
    for (int i = data->start_index; i < data->end_index; i++) {
        local_sum += array[i];
    }

    // Lock the mutex before updating the global sum
    pthread_mutex_lock(&sum_mutex);
    sum += local_sum;
    pthread_mutex_unlock(&sum_mutex);
    
    return NULL;
}

int main() {
    // Initialize the array with random values
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;  // random values between 0 and 99
    }

    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];

    // Initialize the mutex
    if (pthread_mutex_init(&sum_mutex, NULL) != 0) {
        fprintf(stderr, "Mutex initialization failed\n");
        return EXIT_FAILURE;
    }

    // Divide work among threads
    int chunk_size = ARRAY_SIZE / NUM_THREADS;
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].start_index = i * chunk_size;
        thread_data[i].end_index = (i == NUM_THREADS - 1) ? ARRAY_SIZE : (i + 1) * chunk_size;

        // Create threads
        if (pthread_create(&threads[i], NULL, calculate_partial_sum, (void*)&thread_data[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return EXIT_FAILURE;
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Total sum of array elements: %lld\n", sum);

    // Clean up mutex
    pthread_mutex_destroy(&sum_mutex);
    
    return EXIT_SUCCESS;
}