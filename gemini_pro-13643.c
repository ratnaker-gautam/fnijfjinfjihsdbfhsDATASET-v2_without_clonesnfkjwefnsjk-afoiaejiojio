//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: automated
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <stdbool.h>
#include <unistd.h>

#define NUM_THREADS 10
#define NUM_ITERATIONS 1000000
#define WORK_PER_ITERATION 5

static int global_data;

// Mutex for protecting access to global_data
static pthread_mutex_t global_data_mutex = PTHREAD_MUTEX_INITIALIZER;

static void* worker_routine(void* arg) {
    int local_data = 0;
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        // Increment local copy of global data
        local_data += WORK_PER_ITERATION;
        // Sleep to simulate work
        usleep(1);
        // Acquire lock to protect global_data
        pthread_mutex_lock(&global_data_mutex);
        // Increment global copy of global data
        global_data += WORK_PER_ITERATION;
        // Release lock
        pthread_mutex_unlock(&global_data_mutex);
    }
    // Return local copy of global data
    return (void*)local_data;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int total_local_data = 0;

    // Create worker threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, worker_routine, NULL);
    }

    // Join worker threads
    for (int i = 0; i < NUM_THREADS; i++) {
        void* local_data;
        pthread_join(threads[i], &local_data);
        total_local_data += (int)local_data;
    }

    // Check if global_data is equal to the sum of all local copies
    if (global_data == total_local_data) {
        printf("Success: global_data is equal to the sum of all local copies\n");
    } else {
        printf("Error: global_data is not equal to the sum of all local copies\n");
    }

    return 0;
}