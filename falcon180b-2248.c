//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 10
#define BUFFER_SIZE 1024

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for signaling threads
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Array of threads
pthread_t threads[MAX_THREADS];

// Number of active threads
int num_threads = 0;

// Flag to indicate if all threads have finished
int finished = 0;

// Function called by each thread
void *thread_func(void *arg) {
    // Get thread ID
    int tid = (int) arg;

    // Lock mutex before entering critical section
    pthread_mutex_lock(&mutex);

    // Signal main thread that a new thread has started
    pthread_cond_signal(&cond);

    // Wait for turn to read from buffer
    while (num_threads >= 2) {
        pthread_cond_wait(&cond, &mutex);
    }

    // Read from buffer and print to console
    char buffer[BUFFER_SIZE];
    int bytes_read = read(0, buffer, BUFFER_SIZE);
    printf("Thread %d read %d bytes: %s\n", tid, bytes_read, buffer);

    // Unlock mutex after leaving critical section
    pthread_mutex_unlock(&mutex);

    // Signal main thread that a thread has finished
    pthread_cond_signal(&cond);

    // Exit thread
    return NULL;
}

int main() {
    // Initialize variables
    int i;
    char buffer[BUFFER_SIZE];

    // Create threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) i);
        num_threads++;
    }

    // Wait for all threads to finish
    while (num_threads > 0) {
        pthread_cond_wait(&cond, &mutex);
    }

    // Print message and exit
    printf("All threads have finished.\n");
    return 0;
}