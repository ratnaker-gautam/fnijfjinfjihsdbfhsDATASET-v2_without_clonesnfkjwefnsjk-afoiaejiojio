//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: shocked
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Declare the mutex
pthread_mutex_t mutex;

// Declare the condition variable
pthread_cond_t cond;

// Declare the thread function
void *thread_function(void *arg)
{
    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Wait for the condition variable to be signaled
    pthread_cond_wait(&cond, &mutex);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    // Print a message
    printf("Thread %d: I'm awake!\n", (int)arg);

    return NULL;
}

int main()
{
    // Initialize the mutex
    pthread_mutex_init(&mutex, NULL);

    // Initialize the condition variable
    pthread_cond_init(&cond, NULL);

    // Create the thread
    pthread_t thread;
    pthread_create(&thread, NULL, thread_function, NULL);

    // Sleep for a while
    sleep(1);

    // Signal the condition variable
    pthread_cond_signal(&cond);

    // Join the thread
    pthread_join(thread, NULL);

    // Destroy the mutex
    pthread_mutex_destroy(&mutex);

    // Destroy the condition variable
    pthread_cond_destroy(&cond);

    return 0;
}