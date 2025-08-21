//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for synchronization
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Global variable to store current time
time_t current_time;

void update_time(int index) {
    // Sleep for some time to simulate time travel
    sleep(index);

    // Lock mutex before updating time
    pthread_mutex_lock(&mutex);

    // Update current time
    time(&current_time);

    // Notify other threads waiting on condition variable
    pthread_cond_broadcast(&cond);

    // Unlock mutex
    pthread_mutex_unlock(&mutex);
}

void print_time(void *arg) {
    int index = *(int *) arg;

    // Lock mutex before accessing shared variable
    pthread_mutex_lock(&mutex);

    // Wait on condition variable until time is updated
    pthread_cond_wait(&cond, &mutex);

    // Print current time
    printf("Thread %d: Current time is %s\n", index, ctime(&current_time));

    // Unlock mutex
    pthread_mutex_unlock(&mutex);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];
    int i;

    // Create threads
    for (i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, print_time, &ids[i]);
    }

    // Time travel simulation
    for (i = 0; i < NUM_THREADS; i++) {
        update_time(i);
    }

    // Join threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}