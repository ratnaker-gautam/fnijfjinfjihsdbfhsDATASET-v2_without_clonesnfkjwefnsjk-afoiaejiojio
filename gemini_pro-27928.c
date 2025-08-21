//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

// Create a semaphore to protect the shared variable
sem_t semaphore;

// The shared variable
int shared_variable = 0;

// The thread function
void *thread_function(void *arg) {
    // Acquire the semaphore
    sem_wait(&semaphore);

    // Increment the shared variable
    shared_variable++;

    // Release the semaphore
    sem_post(&semaphore);

    return NULL;
}

int main() {
    // Initialize the semaphore
    sem_init(&semaphore, 0, 1);

    // Create a thread pool
    pthread_t thread_pool[10];

    // Create the threads
    for (int i = 0; i < 10; i++) {
        pthread_create(&thread_pool[i], NULL, thread_function, NULL);
    }

    // Join the threads
    for (int i = 0; i < 10; i++) {
        pthread_join(thread_pool[i], NULL);
    }

    // Destroy the semaphore
    sem_destroy(&semaphore);

    // Print the shared variable
    printf("The shared variable is %d\n", shared_variable);

    return 0;
}