//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define NUM_THREADS 4
#define NUM_SHARED_RESOURCES 3

typedef struct {
    int thread_id;
    int shared_resource_id;
} thread_data_t;

sem_t resource_semaphores[NUM_SHARED_RESOURCES];
int shared_resources[NUM_SHARED_RESOURCES];

void *thread_function(void *data) {
    thread_data_t *thread_data = data;

    int thread_id = thread_data->thread_id;
    int shared_resource_id = thread_data->shared_resource_id;

    printf("Thread %d is waiting for shared resource %d...\n", thread_id, shared_resource_id);

    sem_wait(&resource_semaphores[shared_resource_id]);
    printf("Thread %d has acquired shared resource %d.\n", thread_id, shared_resource_id);

    shared_resources[shared_resource_id]++;

    printf("Thread %d is releasing shared resource %d.\n", thread_id, shared_resource_id);

    sem_post(&resource_semaphores[shared_resource_id]);

    return NULL;
}

int main() {
    int i;

    // Initialize semaphores
    for(i = 0; i < NUM_SHARED_RESOURCES; i++) {
        sem_init(&resource_semaphores[i], 0, 1);
    }

    // Initialize shared resources
    for(i = 0; i < NUM_SHARED_RESOURCES; i++) {
        shared_resources[i] = 0;
    }

    // Create threads
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];

    for(i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].shared_resource_id = rand() % NUM_SHARED_RESOURCES;

        pthread_create(&threads[i], NULL, thread_function, &thread_data[i]);
    }

    // Join threads
    for(i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}