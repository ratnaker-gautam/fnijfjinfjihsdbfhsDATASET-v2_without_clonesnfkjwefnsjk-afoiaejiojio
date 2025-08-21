//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex for synchronization
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for signaling
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Number of threads
#define NUM_THREADS 10

// Thread data structure
typedef struct {
    int id;
    char name[20];
} thread_data_t;

// Function executed by each thread
void* thread_function(void* arg) {
    thread_data_t* data = (thread_data_t*) arg;

    // Lock the mutex before accessing shared data
    pthread_mutex_lock(&mutex);

    // Signal that the thread is ready
    printf("Thread %d (%s) is ready\n", data->id, data->name);

    // Wait for all threads to signal readiness
    pthread_cond_wait(&cond, &mutex);

    // Unlock the mutex after accessing shared data
    pthread_mutex_unlock(&mutex);

    // Do some work...
    for (int i = 0; i < 1000000; i++) {
        printf("Thread %d (%s) is working...\n", data->id, data->name);
    }

    return NULL;
}

int main() {
    // Create an array of thread data structures
    thread_data_t threads[NUM_THREADS];

    // Initialize thread data
    for (int i = 0; i < NUM_THREADS; i++) {
        threads[i].id = i + 1;
        sprintf(threads[i].name, "Thread %d", i + 1);
    }

    // Create threads
    pthread_t thread_ids[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&thread_ids[i], NULL, thread_function, &threads[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(thread_ids[i], NULL);
    }

    return 0;
}