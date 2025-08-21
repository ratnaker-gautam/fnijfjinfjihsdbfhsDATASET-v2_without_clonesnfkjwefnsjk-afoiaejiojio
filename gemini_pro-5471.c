//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: scalable
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

// Global variables
int shared_data = 0; // Shared data between threads

// Mutex to protect shared data
pthread_mutex_t mutex;

// Thread function
void *thread_function(void *arg) {
    int local_data = 0; // Local data for each thread
    int i;

    // Loop to simulate work
    for (i = 0; i < 1000000; i++) {
        // Lock the mutex
        pthread_mutex_lock(&mutex);

        // Increment shared data
        shared_data++;

        // Unlock the mutex
        pthread_mutex_unlock(&mutex);

        // Increment local data
        local_data++;
    }

    // Print local data
    printf("Thread %ld: local data = %d\n", pthread_self(), local_data);

    return NULL;
}

int main() {
    // Initialize mutex
    pthread_mutex_init(&mutex, NULL);

    // Create threads
    pthread_t thread1, thread2;
    pthread_create(&thread1, NULL, thread_function, NULL);
    pthread_create(&thread2, NULL, thread_function, NULL);

    // Join threads
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    // Destroy mutex
    pthread_mutex_destroy(&mutex);

    // Print shared data
    printf("Main thread: shared data = %d\n", shared_data);

    return 0;
}