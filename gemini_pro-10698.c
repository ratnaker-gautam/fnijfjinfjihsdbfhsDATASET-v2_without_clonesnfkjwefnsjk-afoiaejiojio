//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// A mutex to protect the shared data
pthread_mutex_t mutex;

// The shared data
int shared_data = 0;

// A thread function
void *thread_function(void *arg) {
    // Get the thread ID
    int id = (int)arg;

    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Increment the shared data
    shared_data++;

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    // Print the thread ID and the shared data
    printf("Thread %d: %d\n", id, shared_data);

    return NULL;
}

int main() {
    // Create a thread pool
    pthread_t threads[4];

    // Create the mutex
    pthread_mutex_init(&mutex, NULL);

    // Create the threads
    for (int i = 0; i < 4; i++) {
        pthread_create(&threads[i], NULL, thread_function, (void *)i);
    }

    // Join the threads
    for (int i = 0; i < 4; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the mutex
    pthread_mutex_destroy(&mutex);

    // Print the final value of the shared data
    printf("Final value of shared data: %d\n", shared_data);

    return 0;
}