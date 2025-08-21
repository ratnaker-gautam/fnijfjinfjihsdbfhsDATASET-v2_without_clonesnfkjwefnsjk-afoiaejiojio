//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the number of threads
#define NUM_THREADS 5

// Define the size of the shared buffer
#define BUFFER_SIZE 10

// Define the mutex and condition variable
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t condition = PTHREAD_COND_INITIALIZER;

// Define the shared buffer
int buffer[BUFFER_SIZE];

// Define the function that each thread will execute
void *thread_function(void *arg) {
    // Get the thread ID
    int thread_id = *(int *) arg;
    
    // Print a message to indicate that the thread has started
    printf("Thread %d has started\n", thread_id);
    
    // Wait for the mutex to be unlocked
    pthread_mutex_lock(&mutex);
    
    // Check if the buffer is full
    while (buffer[thread_id]!= 0) {
        // If the buffer is full, wait for it to be emptied
        pthread_cond_wait(&condition, &mutex);
    }
    
    // Add a value to the buffer
    buffer[thread_id] = thread_id;
    
    // Notify the other threads that the buffer has been updated
    pthread_cond_signal(&condition);
    
    // Unlock the mutex
    pthread_mutex_unlock(&mutex);
    
    // Print a message to indicate that the thread has finished
    printf("Thread %d has finished\n", thread_id);
    
    return NULL;
}

int main() {
    // Create the threads
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, thread_function, &ids[i]);
    }
    
    // Wait for the threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    
    return 0;
}