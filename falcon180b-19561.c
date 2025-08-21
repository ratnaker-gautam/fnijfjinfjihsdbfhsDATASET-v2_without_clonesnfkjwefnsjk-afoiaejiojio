//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex lock for thread synchronization
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for thread signaling
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Number of threads
#define NUM_THREADS 10

// Thread data structure
typedef struct {
    int id;
    char *name;
} thread_data_t;

// Function to be executed by each thread
void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;

    // Lock mutex before accessing shared data
    pthread_mutex_lock(&mutex);

    printf("Thread %d (%s) is running...\n", data->id, data->name);

    // Signal other threads waiting on condition variable
    pthread_cond_signal(&cond);

    // Unlock mutex after accessing shared data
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
        data[i].name = (char *) malloc(10 * sizeof(char));
        sprintf(data[i].name, "Thread %d", i + 1);
    }

    // Create and start threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}