//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

#define MAX_THREADS 4
#define ARRAY_SIZE 1000000

int global_array[ARRAY_SIZE];
long long results[MAX_THREADS] = {0};

// Structure to hold parameters for each thread
typedef struct {
    int thread_id;
    int start_index;
    int end_index;
} thread_data;

// Function to initialize the global array with random values
void initialize_array(int array[], size_t size) {
    for (size_t i = 0; i < size; i++) {
        array[i] = rand() % 100; // Random values between 0 and 99
    }
}

// Function to compute the sum of a portion of the array
void* compute_sum(void* arg) {
    thread_data* data = (thread_data*)arg;
    long long sum = 0;

    for (int i = data->start_index; i < data->end_index; i++) {
        sum += global_array[i];
    }

    results[data->thread_id] = sum;
    pthread_exit(0);
}

// Function to sum up all results from threads
long long total_sum(long long results[], int num_threads) {
    long long total = 0;

    for (int i = 0; i < num_threads; i++) {
        total += results[i];
    }

    return total;
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    initialize_array(global_array, ARRAY_SIZE);

    pthread_t threads[MAX_THREADS];
    thread_data thread_args[MAX_THREADS];
    int chunk_size = ARRAY_SIZE / MAX_THREADS;

    // Create threads to compute sum
    for (int i = 0; i < MAX_THREADS; i++) {
        thread_args[i].thread_id = i;
        thread_args[i].start_index = i * chunk_size;
        thread_args[i].end_index = (i + 1) * chunk_size;

        // Handle the last chunk in case of uneven division
        if (i == MAX_THREADS - 1) {
            thread_args[i].end_index = ARRAY_SIZE;
        }

        int rc = pthread_create(&threads[i], NULL, compute_sum, (void*)&thread_args[i]);
        if (rc) {
            fprintf(stderr, "Error creating thread %d: %d\n", i, rc);
            exit(EXIT_FAILURE);
        }
    }

    // Wait for threads to finish
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Compute total sum from results
    long long final_sum = total_sum(results, MAX_THREADS);
    printf("Total sum of the array is: %lld\n", final_sum);

    return 0;
}