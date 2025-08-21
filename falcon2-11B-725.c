//Falcon2-11B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_THREADS 5

int main() {
    // Create a semaphore to synchronize the threads
    sem_t sem;
    sem_init(&sem, 0, 0);

    // Create an array of threads
    pthread_t threads[NUM_THREADS];

    // Create an array of thread IDs
    int thread_ids[NUM_THREADS];

    // Set the initial thread IDs to 0
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = 0;
    }

    // Create a mutex to protect the thread IDs array
    pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

    // Create a condition variable to signal the threads when their turn is up
    pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

    // Create a function to handle the threads
    void* handle_thread(void* thread_id) {
        // Acquire the mutex
        pthread_mutex_lock(&mutex);

        // Get the thread ID
        int tid = *(int*)thread_id;

        // Increment the thread ID
        thread_ids[tid]++;

        // Wait for the semaphore
        pthread_cond_wait(&cond, &mutex);

        // Print the thread ID
        printf("Thread %d is running...\n", tid);

        // Release the mutex
        pthread_mutex_unlock(&mutex);

        // Wait for the semaphore
        pthread_cond_wait(&cond, &mutex);

        // Decrement the thread ID
        thread_ids[tid]--;

        // Release the mutex
        pthread_mutex_unlock(&mutex);

        // Return the thread ID
        return (void*)thread_id;
    }

    // Create the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, handle_thread, &thread_ids[i]);
    }

    // Wait for the threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the semaphore
    sem_destroy(&sem);

    // Destroy the mutex
    pthread_mutex_destroy(&mutex);

    // Destroy the condition variable
    pthread_cond_destroy(&cond);

    return 0;
}