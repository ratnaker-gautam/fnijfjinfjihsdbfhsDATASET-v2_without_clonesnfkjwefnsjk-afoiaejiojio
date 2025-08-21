//GEMINI-pro DATASET v1.0 Category: Pattern printing ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10

// Mutex to protect shared data
pthread_mutex_t mutex;

// Condition variable to signal when a thread is done
pthread_cond_t cond;

// Shared data
int count = 0;

// Thread function
void *thread_func(void *arg) {
    int id = (int) arg;

    // Acquire the mutex lock
    pthread_mutex_lock(&mutex);

    // Increment the shared count
    count++;

    // Signal that the thread is done
    pthread_cond_signal(&cond);

    // Release the mutex lock
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    // Initialize the mutex and condition variable
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);

    // Create the threads
    pthread_t threads[MAX_THREADS];
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) i);
    }

    // Wait for the threads to finish
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the final value of the shared count
    printf("Final count: %d\n", count);

    // Destroy the mutex and condition variable
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    return 0;
}