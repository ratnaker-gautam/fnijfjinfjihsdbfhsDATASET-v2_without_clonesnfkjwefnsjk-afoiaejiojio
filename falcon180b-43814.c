//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>
#include <unistd.h>

#define NUM_THREADS 10

// Semaphore for controlling access to shared resource
sem_t mutex;

// Function executed by each thread
void *thread_func(void *arg) {
    int id = *(int *) arg;
    int count = 0;

    while (count < 5) {
        // Lock the mutex before accessing shared resource
        sem_wait(&mutex);

        // Critical section
        printf("Thread %d is executing...\n", id);
        sleep(1);

        // Unlock the mutex after accessing shared resource
        sem_post(&mutex);

        count++;
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];
    int i;

    // Initialize semaphore
    sem_init(&mutex, 0, 1);

    // Create threads and pass thread ID as argument
    for (i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, thread_func, &ids[i]);
    }

    // Wait for all threads to finish
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy semaphore
    sem_destroy(&mutex);

    return 0;
}