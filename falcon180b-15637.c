//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4

// Mutex for critical section
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for synchronization
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Data shared among threads
int shared_data[10];

void *thread_func(void *arg) {
    int id = *(int *) arg;
    int count = 0;

    while (count < 10) {
        // Lock mutex before entering critical section
        pthread_mutex_lock(&lock);

        // Check if data is available
        if (shared_data[id]!= 0) {
            printf("Thread %d processing data %d\n", id, shared_data[id]);
            shared_data[id] = 0;
            count++;
        } else {
            // Wait for data to become available
            pthread_cond_wait(&cond, &lock);
        }

        // Unlock mutex after leaving critical section
        pthread_mutex_unlock(&lock);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];

    srand(time(NULL));

    // Initialize thread IDs
    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
    }

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &ids[i]);
    }

    // Generate data and signal threads
    for (int i = 0; i < 10; i++) {
        int id = rand() % NUM_THREADS;
        shared_data[id] = i;
        pthread_cond_signal(&cond);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}