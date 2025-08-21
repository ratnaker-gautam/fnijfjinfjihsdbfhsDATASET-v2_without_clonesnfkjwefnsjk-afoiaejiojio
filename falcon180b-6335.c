//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Configurable parameters
#define NUM_THREADS 4
#define NUM_ITERATIONS 1000000

// Shared data structure
typedef struct {
    int value;
    bool is_locked;
    int lock_owner;
} shared_data_t;

// Function prototypes
void *thread_func(void *arg);
void init_shared_data();
void destroy_shared_data();

int main() {
    // Initialize shared data
    shared_data_t shared_data;
    init_shared_data(&shared_data);

    // Create threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &shared_data);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy shared data
    destroy_shared_data(&shared_data);

    return 0;
}

void *thread_func(void *arg) {
    shared_data_t *shared_data = arg;

    // Lock shared data
    int lock_owner = -1;
    while (true) {
        if (!shared_data->is_locked) {
            shared_data->is_locked = true;
            shared_data->lock_owner = lock_owner;
            break;
        }
        lock_owner++;
    }

    // Perform iterations
    int iterations = 0;
    while (iterations < NUM_ITERATIONS) {
        shared_data->value++;
        iterations++;
    }

    // Unlock shared data
    shared_data->is_locked = false;
    shared_data->lock_owner = -1;

    return NULL;
}

void init_shared_data(shared_data_t *shared_data) {
    shared_data->value = 0;
    shared_data->is_locked = false;
    shared_data->lock_owner = -1;
}

void destroy_shared_data(shared_data_t *shared_data) {
    // Do nothing
}