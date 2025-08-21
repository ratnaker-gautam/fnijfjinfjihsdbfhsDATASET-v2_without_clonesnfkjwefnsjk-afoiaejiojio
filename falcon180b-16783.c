//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define maximum number of threads
#define MAX_THREADS 10

// Define structure for thread data
typedef struct {
    int thread_id;
    void *(*start_routine)(void *);
    void *arg;
} thread_data_t;

// Function to start a new thread
void *thread_start(void *data) {
    thread_data_t *thread_data = (thread_data_t *)data;

    // Call user-defined start routine
    thread_data->start_routine(thread_data->arg);

    return NULL;
}

// Function to wait for all threads to finish
void wait_for_threads(thread_data_t threads[], int num_threads) {
    int i;
    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i].thread_id, NULL);
    }
}

// Function to create a new thread
int create_thread(thread_data_t *thread_data, int *thread_id) {
    pthread_t thread;
    int ret;

    // Create new thread
    ret = pthread_create(&thread, NULL, thread_start, thread_data);
    if (ret!= 0) {
        printf("Error: Unable to create thread, returning %d\n", ret);
        return ret;
    }

    // Store thread ID
    *thread_id = thread;

    return 0;
}

// Main function
int main() {
    int i;
    thread_data_t threads[MAX_THREADS];
    pthread_t thread_ids[MAX_THREADS];

    // Initialize thread data
    for (i = 0; i < MAX_THREADS; i++) {
        threads[i].thread_id = 0;
        threads[i].start_routine = NULL;
        threads[i].arg = NULL;
    }

    // Create threads
    for (i = 0; i < MAX_THREADS; i++) {
        create_thread(&threads[i], &thread_ids[i]);
    }

    // Wait for threads to finish
    wait_for_threads(threads, MAX_THREADS);

    return 0;
}