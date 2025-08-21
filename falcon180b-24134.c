//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for signaling
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Global data to be shared among threads
int shared_data = 0;

// Function to be executed by each thread
void* thread_func(void* arg) {
    int id = *(int*) arg;
    printf("Thread %d started\n", id);

    // Lock the mutex before entering critical section
    pthread_mutex_lock(&mutex);

    // Wait for turn using condition variable
    printf("Thread %d waiting for turn...\n", id);
    pthread_cond_wait(&cond, &mutex);

    // Critical section
    printf("Thread %d in critical section\n", id);
    shared_data++;
    printf("Thread %d incremented shared_data to %d\n", id, shared_data);

    // Signal next thread
    printf("Thread %d signaling next thread\n", id);
    pthread_cond_signal(&cond);

    // Unlock the mutex after leaving critical section
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    pthread_t threads[5];
    int ids[5] = {1, 2, 3, 4, 5};

    // Create 5 threads
    for(int i=0; i<5; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void*)&ids[i]);
    }

    // Join with each thread
    for(int i=0; i<5; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}