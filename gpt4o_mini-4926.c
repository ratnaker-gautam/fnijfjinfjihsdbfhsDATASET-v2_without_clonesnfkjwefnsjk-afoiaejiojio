//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 4
#define DATA_SIZE 1024
#define MAX_VAL 100

int data[DATA_SIZE]; // Shared data array
int results[NUM_THREADS]; // Store results for each thread
pthread_mutex_t mutex; // Mutex for synchronization

void* calculate_max(void* arg) {
    int thread_id = *((int*)arg);
    int start = (DATA_SIZE / NUM_THREADS) * thread_id;
    int end = (DATA_SIZE / NUM_THREADS) * (thread_id + 1);
    int local_max = 0;

    for (int i = start; i < end; i++) {
        if (data[i] > local_max) {
            local_max = data[i];
        }
    }

    // Lock the mutex before writing the result
    pthread_mutex_lock(&mutex);
    results[thread_id] = local_max;
    pthread_mutex_unlock(&mutex);

    pthread_exit(NULL);
}

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Fill the data array with random values
    for (int i = 0; i < DATA_SIZE; i++) {
        data[i] = rand() % MAX_VAL;
    }

    // Initialize the mutex
    pthread_mutex_init(&mutex, NULL);

    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        if (pthread_create(&threads[i], NULL, calculate_max, (void*)&thread_ids[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            exit(EXIT_FAILURE);
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Calculate the final maximum value
    int final_max = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        if (results[i] > final_max) {
            final_max = results[i];
        }
    }

    printf("The maximum value in the array is: %d\n", final_max);

    // Clean up
    pthread_mutex_destroy(&mutex);
    return 0;
}