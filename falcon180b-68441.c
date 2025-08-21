//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for synchronization
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Number of threads
#define NUM_THREADS 10

// Structure for passing data to threads
typedef struct {
    int id;
    char *message;
} thread_data_t;

// Function to be executed by each thread
void *print_message(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int id = data->id;
    char *message = data->message;

    // Lock the mutex before entering the critical section
    pthread_mutex_lock(&mutex);

    // Print the message with thread ID
    printf("Thread %d: %s\n", id, message);

    // Unlock the mutex after leaving the critical section
    pthread_mutex_unlock(&mutex);

    return NULL;
}

// Main function
int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];

    // Initialize thread data
    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
        data[i].message = (char *) malloc(20);
        sprintf(data[i].message, "Hello from thread %d", i + 1);
    }

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, print_message, &data[i]);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}