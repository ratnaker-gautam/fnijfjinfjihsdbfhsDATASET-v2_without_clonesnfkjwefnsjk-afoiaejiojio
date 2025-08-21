//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex lock
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable
pthread_cond_t cv = PTHREAD_COND_INITIALIZER;

// Number of threads
#define NUM_THREADS 10

// Thread data
typedef struct {
    int id;
    int count;
} ThreadData;

// Function to be executed by each thread
void *count_to_ten(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    int count = 0;

    // Lock mutex before accessing shared data
    pthread_mutex_lock(&mutex);

    // Wait for all threads to reach this point
    pthread_cond_wait(&cv, &mutex);

    // Increment count and print thread ID
    data->count = count++;
    printf("Thread %d counted to %d\n", data->id, count);

    // Signal other threads to continue
    pthread_cond_signal(&cv);

    // Unlock mutex
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData data[NUM_THREADS];

    // Initialize thread data
    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
        data[i].count = 0;
    }

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, count_to_ten, &data[i]);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}