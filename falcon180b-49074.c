//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the maximum number of threads that can run concurrently
#define MAX_THREADS 10

// Define the number of iterations each thread should perform
#define ITERATIONS 1000000

// Define the shared data structure
typedef struct {
    int count;
    pthread_mutex_t lock;
} shared_data_t;

// Function to initialize the shared data structure
void init_shared_data(shared_data_t *data) {
    data->count = 0;
    pthread_mutex_init(&data->lock, NULL);
}

// Function to increment the count in the shared data structure
void increment_count(shared_data_t *data) {
    pthread_mutex_lock(&data->lock);
    data->count++;
    pthread_mutex_unlock(&data->lock);
}

// Function to print the final count in the shared data structure
void print_final_count(shared_data_t *data) {
    pthread_mutex_lock(&data->lock);
    printf("Final count: %d\n", data->count);
    pthread_mutex_unlock(&data->lock);
}

// Function to run in each thread
void *run_thread(void *arg) {
    shared_data_t *data = arg;
    for (int i = 0; i < ITERATIONS; i++) {
        increment_count(data);
    }
    return NULL;
}

int main() {
    // Initialize the shared data structure
    shared_data_t data;
    init_shared_data(&data);

    // Create the threads
    pthread_t threads[MAX_THREADS];
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, run_thread, &data);
    }

    // Join the threads
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the final count
    print_final_count(&data);

    return 0;
}