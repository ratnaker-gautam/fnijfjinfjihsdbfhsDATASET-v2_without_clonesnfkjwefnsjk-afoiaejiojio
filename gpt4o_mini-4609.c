//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define ARRAY_SIZE 1000000
#define NUM_THREADS 4

// Global array for storing data
int data[ARRAY_SIZE];
long long results[NUM_THREADS];

// Function for filled with random values
void fill_array() {
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        data[i] = rand() % 1000; // Random values between 0 and 999
    }
}

// Structure to pass data to threads
typedef struct {
    int thread_id;
    int num_threads;
} ThreadData;

// Function to compute the sum of a part of the array
void* compute_sum(void* arg) {
    ThreadData* thread_data = (ThreadData*)arg;
    int thread_id = thread_data->thread_id;
    int num_threads = thread_data->num_threads;

    long long sum = 0;
    int chunk_size = ARRAY_SIZE / num_threads;
    int start_index = thread_id * chunk_size;
    int end_index = (thread_id + 1) * chunk_size;

    for (int i = start_index; i < end_index; i++) {
        sum += data[i];
    }

    results[thread_id] = sum;
    return NULL;
}

// Function to calculate total sum using multi-threading
long long total_sum(int num_threads) {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];

    for (int i = 0; i < num_threads; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].num_threads = num_threads;
        pthread_create(&threads[i], NULL, compute_sum, (void*)&thread_data[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    // Aggregate results from each thread
    long long total = 0;
    for (int i = 0; i < num_threads; i++) {
        total += results[i];
    }

    return total;
}

int main() {
    // Fill the array with random values
    fill_array();

    // Calculate the total sum using 4 threads
    long long sum = total_sum(NUM_THREADS);
    
    // Display the result
    printf("Total Sum: %lld\n", sum);
    
    return 0;
}