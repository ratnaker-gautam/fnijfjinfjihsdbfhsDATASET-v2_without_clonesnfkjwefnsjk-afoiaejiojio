//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for waiting
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Number of threads
#define NUM_THREADS 10

// Data shared among threads
int shared_data = 0;

// Function executed by each thread
void *thread_func(void *arg) {
    int id = *(int *) arg;
    int local_data = 0;

    // Lock mutex before accessing shared data
    pthread_mutex_lock(&mutex);
    shared_data += id;
    local_data = shared_data;
    pthread_mutex_unlock(&mutex);

    // Notify main thread that a thread has finished
    pthread_cond_signal(&cond);

    // Exit thread
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, thread_func, &ids[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print final value of shared data
    printf("Final value of shared data: %d\n", shared_data);

    return 0;
}