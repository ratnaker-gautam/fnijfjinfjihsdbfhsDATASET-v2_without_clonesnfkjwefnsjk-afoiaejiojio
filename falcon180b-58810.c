//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// The number of threads
#define NUM_THREADS 5

// The size of the shared buffer
#define BUFFER_SIZE 100

// The mutex for synchronizing access to the buffer
pthread_mutex_t buffer_mutex = PTHREAD_MUTEX_INITIALIZER;

// The shared buffer
char buffer[BUFFER_SIZE];

// The thread IDs
pthread_t threads[NUM_THREADS];

// The thread function
void *thread_function(void *arg) {
    // Get the thread ID
    int thread_id = *(int *) arg;

    // Print a message to identify the thread
    printf("Thread %d started\n", thread_id);

    // Wait for the previous thread to finish writing to the buffer
    pthread_mutex_lock(&buffer_mutex);

    // Write to the buffer
    int i;
    for (i = 0; i < 10; i++) {
        buffer[thread_id * 10 + i] = 'A' + thread_id;
    }

    // Print a message to indicate that the thread is done writing
    printf("Thread %d finished writing\n", thread_id);

    // Signal the next thread to start writing
    pthread_mutex_unlock(&buffer_mutex);

    return NULL;
}

// The main function
int main() {
    // Create the threads
    int i;
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_function, (void *) &i);
    }

    // Wait for the threads to finish
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the contents of the buffer
    printf("Buffer contents:\n");
    for (i = 0; i < BUFFER_SIZE; i++) {
        if (buffer[i]!= '\0') {
            printf("%c", buffer[i]);
        }
    }
    printf("\n");

    return 0;
}