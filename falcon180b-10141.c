//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex lock
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

// Condition variable
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Number of threads
#define NUM_THREADS 10

// Data shared between threads
int shared_data = 0;

// Function executed by each thread
void* thread_function(void* arg) {
    int id = *(int*) arg;

    printf("Thread %d started.\n", id);

    // Lock mutex before accessing shared data
    pthread_mutex_lock(&lock);
    shared_data++;
    printf("Thread %d incremented shared_data to %d.\n", id, shared_data);
    pthread_mutex_unlock(&lock);

    // Signal main thread that a thread has finished
    pthread_cond_signal(&cond);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];

    // Initialize thread IDs
    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
    }

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_function, &ids[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All threads have finished.\n");

    return 0;
}