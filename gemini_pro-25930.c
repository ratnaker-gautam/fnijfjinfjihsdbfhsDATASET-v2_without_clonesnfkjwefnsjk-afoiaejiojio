//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex to protect shared data
pthread_mutex_t mutex;

// Condition variable to signal when shared data is ready
pthread_cond_t cond;

// Shared data
volatile int data;

// Thread function
void *thread_function(void *arg)
{
    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Wait until the shared data is ready
    while (data == 0) {
        pthread_cond_wait(&cond, &mutex);
    }

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    // Process the shared data
    printf("Thread %lu: %d\n", pthread_self(), data);

    return NULL;
}

int main()
{
    // Initialize the mutex and condition variable
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);

    // Create a thread
    pthread_t thread;
    pthread_create(&thread, NULL, thread_function, NULL);

    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Set the shared data
    data = 10;

    // Signal that the shared data is ready
    pthread_cond_signal(&cond);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    // Join the thread
    pthread_join(thread, NULL);

    // Destroy the mutex and condition variable
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    return 0;
}