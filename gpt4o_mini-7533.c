//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

// Define the number of threads to simulate calculations
#define NUM_THREADS 4
#define ITERATIONS 10000000

// Shared data structure to hold results from each thread
typedef struct {
    long sum;
    pthread_mutex_t mutex;
} SharedData;

// Function for each thread to perform intensive calculations
void* calculate_sum(void* arg) {
    SharedData* data = (SharedData*)arg;
    long local_sum = 0;

    // Simulating an intensive computation
    for (long i = 0; i < ITERATIONS; ++i) {
        local_sum += i;
    }

    // Lock the mutex before updating shared data
    pthread_mutex_lock(&data->mutex);
    data->sum += local_sum;
    pthread_mutex_unlock(&data->mutex);

    return NULL;
}

// Function to display results in futuristic style
void display_results(long total) {
    printf("------------------------------------\n");
    printf("|              RESULTS              |\n");
    printf("------------------------------------\n");
    printf(" Total Sum Computed: %ld\n", total);
    printf("------------------------------------\n");
    printf("       Simulation completed.        \n");
    printf("------------------------------------\n");
}

int main() {
    pthread_t threads[NUM_THREADS];
    SharedData shared_data;
    shared_data.sum = 0;
    pthread_mutex_init(&shared_data.mutex, NULL);

    // Start time measurement
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    // Create threads to perform the sum calculations
    for (int i = 0; i < NUM_THREADS; ++i) {
        if (pthread_create(&threads[i], NULL, calculate_sum, (void*)&shared_data) != 0) {
            fprintf(stderr, "Error creating thread\n");
            return EXIT_FAILURE;
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; ++i) {
        pthread_join(threads[i], NULL);
    }

    // End time measurement
    clock_gettime(CLOCK_MONOTONIC, &end);
    long total_time = (end.tv_sec - start.tv_sec) * 1e9 + (end.tv_nsec - start.tv_nsec);

    // Display final results
    display_results(shared_data.sum);
    printf("Execution Time: %ld ns\n", total_time);

    // Cleanup
    pthread_mutex_destroy(&shared_data.mutex);
    return EXIT_SUCCESS;
}