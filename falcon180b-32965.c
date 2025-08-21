//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for synchronization
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Array of threads
pthread_t threads[MAX_THREADS];

// Number of threads currently in the critical section
int count = 0;

void* thread_func(void* arg) {
    // Lock the mutex before entering critical section
    pthread_mutex_lock(&mutex);

    // Wait until there is room in the critical section
    while (count == MAX_THREADS) {
        pthread_cond_wait(&cond, &mutex);
    }

    // Increment the count of threads in critical section
    count++;

    // Signal that a thread has left the critical section
    pthread_cond_signal(&cond);

    // Unlock the mutex after leaving critical section
    pthread_mutex_unlock(&mutex);

    // Print thread ID and message
    printf("Thread %lu: Entered critical section\n", (unsigned long) pthread_self());

    sleep(1);

    // Print thread ID and message
    printf("Thread %lu: Left critical section\n", (unsigned long) pthread_self());

    return NULL;
}

int main() {
    int i;

    // Create threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, NULL);
    }

    // Join threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}