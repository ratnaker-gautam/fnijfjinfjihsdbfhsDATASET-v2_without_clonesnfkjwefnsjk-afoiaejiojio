//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex for synchronization
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for signaling
pthread_cond_t condition = PTHREAD_COND_INITIALIZER;

// Number of threads
#define NUM_THREADS 10

// Function to be executed by each thread
void *runner(void *arg) {
    // Get the thread ID
    int thread_id = *(int *) arg;

    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Signal the main thread that this thread is ready
    pthread_cond_signal(&condition);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    // Print the thread ID
    printf("Thread %d is running\n", thread_id);

    // Sleep for a random amount of time
    sleep(rand() % 5);

    // Exit the thread
    pthread_exit(NULL);
}

// Main function
int main() {
    // Create an array of thread IDs
    int thread_ids[NUM_THREADS];

    // Create the threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, runner, &thread_ids[i]);
    }

    // Wait for the threads to signal that they are ready
    pthread_cond_wait(&condition, &mutex);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    // Print a message
    printf("All threads have been created and are ready to run\n");

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print a message
    printf("All threads have finished running\n");

    // Exit the program
    return 0;
}