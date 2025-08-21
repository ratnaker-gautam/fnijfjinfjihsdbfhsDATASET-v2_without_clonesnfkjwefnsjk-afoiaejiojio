//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 5

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for synchronization
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Array to store thread IDs
pthread_t threads[MAX_THREADS];

// Function to be executed by each thread
void *count_steps(void *arg) {
    int id = *(int *) arg;
    int steps = 0;

    while (1) {
        // Lock the mutex before entering critical section
        pthread_mutex_lock(&mutex);

        // Wait for turn
        printf("Thread %d is waiting...\n", id);
        pthread_cond_wait(&cond, &mutex);
        printf("Thread %d got turn.\n", id);

        // Update steps and display
        steps++;
        printf("Thread %d took %d steps.\n", id, steps);

        // Unlock the mutex after leaving critical section
        pthread_mutex_unlock(&mutex);

        // Sleep for some time
        sleep(1);
    }

    return NULL;
}

int main() {
    int i;

    // Create threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, count_steps, (void *) &i);
    }

    // Join threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}