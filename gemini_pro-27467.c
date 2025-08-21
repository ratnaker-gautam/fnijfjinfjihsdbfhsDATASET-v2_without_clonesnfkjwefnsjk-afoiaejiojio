//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex to protect shared data
pthread_mutex_t mutex;

// Condition variable to wait for shared data to be ready
pthread_cond_t cond;

// Shared data
int shared_data = 0;

// Thread function that increments shared data
void *thread_func(void *arg) {
    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Wait for shared data to be ready
    while (shared_data == 0) {
        pthread_cond_wait(&cond, &mutex);
    }

    // Increment shared data
    shared_data++;

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    // Initialize the mutex and condition variable
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);

    // Create a thread
    pthread_t thread;
    pthread_create(&thread, NULL, thread_func, NULL);

    // Wait for the thread to finish
    pthread_join(thread, NULL);

    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Print the shared data
    printf("Shared data: %d\n", shared_data);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    // Destroy the mutex and condition variable
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    return 0;
}