//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: rigorous
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <stdbool.h>

// Mutex to protect shared data
pthread_mutex_t lock;

// Condition variable to wait for work
pthread_cond_t work;

// Shared data
bool done;

// Thread function
void *thread_func(void *arg)
{
    // Acquire the lock
    pthread_mutex_lock(&lock);

    // Wait for work
    while (!done)
    {
        pthread_cond_wait(&work, &lock);
    }

    // Release the lock
    pthread_mutex_unlock(&lock);

    return NULL;
}

int main()
{
    // Initialize the mutex and condition variable
    pthread_mutex_init(&lock, NULL);
    pthread_cond_init(&work, NULL);

    // Create a thread
    pthread_t thread;
    pthread_create(&thread, NULL, thread_func, NULL);

    // Sleep for a while
    sleep(1);

    // Acquire the lock
    pthread_mutex_lock(&lock);

    // Signal the condition variable
    done = true;
    pthread_cond_signal(&work);

    // Release the lock
    pthread_mutex_unlock(&lock);

    // Join the thread
    pthread_join(thread, NULL);

    // Destroy the mutex and condition variable
    pthread_mutex_destroy(&lock);
    pthread_cond_destroy(&work);

    return 0;
}