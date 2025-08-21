//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex lock for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for thread synchronization
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Number of threads
#define NUM_THREADS 5

// Thread data structure
struct thread_data {
    int id;
    int sum;
};

// Function to be executed by each thread
void *sum_thread(void *arg) {
    struct thread_data *data = arg;
    int id = data->id;
    int sum = 0;

    // Lock mutex before entering critical section
    pthread_mutex_lock(&mutex);

    // Wait for all threads to enter critical section
    pthread_cond_wait(&cond, &mutex);

    // Calculate sum in critical section
    for (int i = 0; i < 100000; i++) {
        sum += i;
    }

    // Signal other threads that this thread is done
    pthread_cond_signal(&cond);

    // Unlock mutex after leaving critical section
    pthread_mutex_unlock(&mutex);

    // Print thread ID and sum
    printf("Thread %d calculated sum: %d\n", id, sum);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data data[NUM_THREADS];

    // Initialize thread data
    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].id = i;
        data[i].sum = 0;
    }

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, sum_thread, &data[i]);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}