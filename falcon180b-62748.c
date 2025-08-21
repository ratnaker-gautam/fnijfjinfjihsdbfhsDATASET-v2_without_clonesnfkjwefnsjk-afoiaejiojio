//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define STACK_SIZE (1024 * 1024) // 1 MB

// Mutex for synchronizing thread creation
pthread_mutex_t thread_mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for notifying main thread when a worker thread finishes
pthread_cond_t finished_cond = PTHREAD_COND_INITIALIZER;

// Array of thread IDs
pthread_t threads[MAX_THREADS];

// Number of active threads
int num_threads = 0;

// Function called by each worker thread
void* worker(void* arg) {
    int id = *(int*) arg;
    printf("Worker %d started\n", id);

    // Do some work...

    printf("Worker %d finished\n", id);

    // Notify main thread that this worker is done
    pthread_mutex_lock(&thread_mutex);
    num_threads--;
    printf("Number of active threads: %d\n", num_threads);
    pthread_cond_signal(&finished_cond);
    pthread_mutex_unlock(&thread_mutex);

    return NULL;
}

int main() {
    int i;

    // Initialize random seed
    srand(time(NULL));

    // Create worker threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, worker, (void*) &i);
        printf("Created thread %d\n", i);

        // Wait for thread to start before creating another one
        pthread_mutex_lock(&thread_mutex);
        while (num_threads >= MAX_THREADS) {
            pthread_cond_wait(&finished_cond, &thread_mutex);
        }
        pthread_mutex_unlock(&thread_mutex);
    }

    // Wait for all worker threads to finish
    pthread_mutex_lock(&thread_mutex);
    while (num_threads > 0) {
        pthread_cond_wait(&finished_cond, &thread_mutex);
    }
    pthread_mutex_unlock(&thread_mutex);

    return 0;
}