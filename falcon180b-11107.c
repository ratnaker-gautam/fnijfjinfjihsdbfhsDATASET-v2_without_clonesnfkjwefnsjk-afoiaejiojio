//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex for synchronization
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for signaling
pthread_cond_t condition = PTHREAD_COND_INITIALIZER;

// Number of threads
#define NUM_THREADS 5

// Thread data structure
struct thread_data {
    int thread_id;
    int count;
};

// Function executed by each thread
void* thread_function(void* arg) {
    struct thread_data* data = (struct thread_data*) arg;
    int thread_id = data->thread_id;
    int count = data->count;

    // Lock the mutex before accessing shared resources
    pthread_mutex_lock(&mutex);

    // Wait for the previous thread to signal
    pthread_cond_wait(&condition, &mutex);

    // Increment the count
    count++;

    // Signal the next thread
    pthread_cond_signal(&condition);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    // Print the thread ID and count
    printf("Thread %d completed with count %d\n", thread_id, count);

    return NULL;
}

int main() {
    // Create an array of thread data structures
    struct thread_data threads[NUM_THREADS];

    // Initialize the thread data
    for (int i = 0; i < NUM_THREADS; i++) {
        threads[i].thread_id = i + 1;
        threads[i].count = 0;
    }

    // Create the threads
    pthread_t threads_id[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads_id[i], NULL, thread_function, &threads[i]);
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads_id[i], NULL);
    }

    return 0;
}