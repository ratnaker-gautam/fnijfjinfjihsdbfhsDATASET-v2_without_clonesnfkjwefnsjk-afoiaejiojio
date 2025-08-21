//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Declare a mutex to protect shared critical section
pthread_mutex_t mutex;

// Declare a condition variable to signal when the critical section is unlocked
pthread_cond_t cond;

// Declare a global variable to keep track of the number of threads waiting on the condition variable
int waiting_threads = 0;

// Define the critical section
void* critical_section(void* arg) {
    // Acquire the mutex before entering the critical section
    pthread_mutex_lock(&mutex);

    // Increment the number of threads waiting on the condition variable
    waiting_threads++;

    // Release the mutex and wait for the condition variable to be signaled
    pthread_mutex_unlock(&mutex);
    pthread_cond_wait(&cond, &mutex);

    // Acquire the mutex again now that the condition variable has been signaled
    pthread_mutex_lock(&mutex);

    // Decrement the number of threads waiting on the condition variable
    waiting_threads--;

    // Perform some critical operations
    printf("Critical section\n");

    // Release the mutex when finished
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    // Initialize the mutex and condition variable
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);

    // Create a thread pool of 10 threads
    pthread_t threads[10];
    for (int i = 0; i < 10; i++) {
        pthread_create(&threads[i], NULL, critical_section, NULL);
    }

    // Wait for all threads to finish
    for (int i = 0; i < 10; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the mutex and condition variable
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    return 0;
}