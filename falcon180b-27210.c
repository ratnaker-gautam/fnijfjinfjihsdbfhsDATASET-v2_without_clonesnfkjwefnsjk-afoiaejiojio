//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: Romeo and Juliet
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for synchronization
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Number of threads
#define NUM_THREADS 10

// Structure for passing data to threads
typedef struct {
    int id;
    char name[20];
} thread_data_t;

// Function to be executed by each thread
void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;

    // Lock mutex before entering critical section
    pthread_mutex_lock(&mutex);

    // Wait for turn using condition variable
    printf("Thread %d (%s) waiting...\n", data->id, data->name);
    pthread_cond_wait(&cond, &mutex);

    // Critical section
    printf("Thread %d (%s) in critical section\n", data->id, data->name);

    // Signal next thread
    pthread_cond_signal(&cond);

    // Unlock mutex after leaving critical section
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];

    // Initialize thread data
    for (int i = 0; i < NUM_THREADS; i++) {
        sprintf(data[i].name, "Thread %d", i + 1);
        data[i].id = i + 1;
    }

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}