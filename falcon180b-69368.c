//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

// Define the maximum number of threads
#define MAX_THREADS 10

// Define the mutex and semaphore
pthread_mutex_t mutex;
sem_t sem;

// Define the thread data structure
typedef struct {
    int id; // Thread ID
    int value; // Value to print
} thread_data_t;

// Function to be executed by each thread
void* thread_function(void* arg) {
    thread_data_t* data = (thread_data_t*) arg;

    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Print the value
    printf("Thread %d: %d\n", data->id, data->value);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    // Signal the semaphore
    sem_post(&sem);

    return NULL;
}

// Main function
int main() {
    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_THREADS];
    int i;

    // Initialize the mutex and semaphore
    pthread_mutex_init(&mutex, NULL);
    sem_init(&sem, 0, 0);

    // Create the threads
    for (i = 0; i < MAX_THREADS; i++) {
        data[i].id = i + 1;
        data[i].value = i * 10;

        pthread_create(&threads[i], NULL, thread_function, &data[i]);
    }

    // Wait for all threads to finish
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the mutex and semaphore
    pthread_mutex_destroy(&mutex);
    sem_destroy(&sem);

    return 0;
}