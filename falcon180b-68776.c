//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex used to protect access to shared variable
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable used to signal threads
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Shared variable
int shared_var = 0;

void *thread_func(void *arg) {
    int id = *(int *) arg;
    int count = 0;

    // Lock mutex to protect access to shared variable
    pthread_mutex_lock(&mutex);

    // Increment shared variable
    shared_var++;

    // Unlock mutex
    pthread_mutex_unlock(&mutex);

    // Signal main thread that thread has completed
    pthread_cond_signal(&cond);

    // Wait for main thread to signal that all threads have completed
    pthread_cond_wait(&cond, &mutex);

    // Print thread ID and number of times shared variable was incremented
    printf("Thread %d incremented shared variable %d times\n", id, count);

    // Unlock mutex
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    pthread_t threads[10];
    int ids[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

    // Create threads
    for (int i = 0; i < 10; i++) {
        pthread_create(&threads[i], NULL, thread_func, &ids[i]);
    }

    // Wait for threads to complete
    for (int i = 0; i < 10; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}