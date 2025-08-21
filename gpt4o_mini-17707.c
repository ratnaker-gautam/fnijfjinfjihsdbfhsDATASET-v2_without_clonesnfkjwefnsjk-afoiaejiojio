//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define ARRAY_SIZE 1000
#define NUM_THREADS 4

int data[ARRAY_SIZE];
long long results[NUM_THREADS];

typedef struct {
    int thread_id;
    int start_index;
    int end_index;
} thread_data_t;

// Function that each thread will execute
void* compute_sum(void* arg) {
    thread_data_t *data = (thread_data_t *)arg;
    long long sum = 0;

    for (int i = data->start_index; i < data->end_index; i++) {
        sum += data->thread_id + data->thread_id; // Simulate computation
    }

    results[data->thread_id] = sum;
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];
    int chunk_size = ARRAY_SIZE / NUM_THREADS;

    // Initialize the data
    for (int i = 0; i < ARRAY_SIZE; i++) {
        data[i] = i + 1; // Fill the array with numbers 1-1000
    }

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].start_index = i * chunk_size;
        thread_data[i].end_index = (i + 1) * chunk_size;

        if (pthread_create(&threads[i], NULL, compute_sum, (void *)&thread_data[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return EXIT_FAILURE;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Combine results
    long long final_result = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        final_result += results[i];
    }

    printf("Final Computed Sum: %lld\n", final_result);
    pthread_exit(NULL);
}