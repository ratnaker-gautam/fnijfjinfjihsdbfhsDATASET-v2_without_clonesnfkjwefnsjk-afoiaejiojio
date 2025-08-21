//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_THREADS 5
#define NUM_SHARED_RESOURCES 3

int shared_resources[NUM_SHARED_RESOURCES];
sem_t mutex[NUM_SHARED_RESOURCES];

// Function prototypes
void *thread_func(void *arg);
void init_semaphores();

int main() {
    pthread_t threads[NUM_THREADS];
    int i;

    // Initialize semaphores
    init_semaphores();

    // Create threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *)i);
    }

    // Join threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

void init_semaphores() {
    int i;

    for (i = 0; i < NUM_SHARED_RESOURCES; i++) {
        sem_init(&mutex[i], 0, 1);
    }
}

void *thread_func(void *arg) {
    int thread_id = (int)arg;
    int i;

    // Do some work
    for (i = 0; i < 1000000; i++) {
        shared_resources[thread_id % NUM_SHARED_RESOURCES]++;
    }

    // Signal that thread is done
    sem_post(&mutex[thread_id % NUM_SHARED_RESOURCES]);

    return NULL;
}