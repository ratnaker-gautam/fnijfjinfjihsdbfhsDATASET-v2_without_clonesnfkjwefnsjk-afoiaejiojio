//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

// Define the number of threads to use
#define NUM_THREADS 4

// Define the number of iterations for each thread
#define ITERATIONS 100000

// Define the shared data structure
typedef struct {
    int value;
    int lock;
} SharedData;

// Define the thread function
void* thread_func(void* arg) {
    // Get the thread ID
    int thread_id = *(int*) arg;

    // Get a pointer to the shared data
    SharedData* shared_data = (SharedData*) malloc(sizeof(SharedData));
    shared_data->value = 0;
    shared_data->lock = 0;

    // Initialize the thread-specific data
    int thread_data = thread_id;

    // Perform the computation
    for (int i = 0; i < ITERATIONS; i++) {
        // Lock the shared data
        while (__sync_lock_test_and_set(&shared_data->lock, 1)) {
            // Spin until the lock is acquired
        }

        // Increment the shared value
        shared_data->value++;

        // Unlock the shared data
        __sync_lock_release(&shared_data->lock);
    }

    // Print the results
    printf("Thread %d completed %d iterations\n", thread_id, ITERATIONS);
    printf("Thread %d computed a value of %d\n", thread_id, shared_data->value);

    // Free the shared data
    free(shared_data);

    // Exit the thread
    return NULL;
}

// Define the main function
int main() {
    // Allocate the threads
    pthread_t threads[NUM_THREADS];

    // Create the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void*) &i);
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Exit the program
    return 0;
}