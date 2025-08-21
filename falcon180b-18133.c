//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_THREADS 10
#define MAX_SEMAPHORE_VALUE 5

// Global variables
int shared_data = 0;
sem_t semaphore;

// Function prototypes
void *thread_func(void *param);
void init_semaphore();

// Main function
int main() {
    pthread_t threads[MAX_THREADS];
    int i;

    // Initialize semaphore
    init_semaphore();

    // Create threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void*)i);
    }

    // Join threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

// Thread function
void *thread_func(void *param) {
    int id = (int)param;
    int ret;

    // Wait for semaphore
    ret = sem_wait(&semaphore);
    if (ret!= 0) {
        printf("Thread %d failed to acquire semaphore\n", id);
        exit(1);
    }

    // Critical section
    shared_data++;
    printf("Thread %d incremented shared_data to %d\n", id, shared_data);

    // Release semaphore
    ret = sem_post(&semaphore);
    if (ret!= 0) {
        printf("Thread %d failed to release semaphore\n", id);
        exit(1);
    }

    return NULL;
}

// Initialize semaphore
void init_semaphore() {
    int ret;

    // Create semaphore with initial value of 0
    ret = sem_init(&semaphore, 0, 0);
    if (ret!= 0) {
        printf("Failed to initialize semaphore\n");
        exit(1);
    }
}