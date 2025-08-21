//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

// Define the maximum number of threads
#define MAX_THREADS 10

// Define the semaphore for synchronization
sem_t sem;

// Define the thread data structure
typedef struct {
    int id;
    char *name;
} thread_data_t;

// Define the thread function
void *thread_function(void *data) {
    thread_data_t *thread_data = (thread_data_t *) data;
    printf("Thread %d started: %s\n", thread_data->id, thread_data->name);
    // Simulate some work
    usleep(100000);
    printf("Thread %d finished: %s\n", thread_data->id, thread_data->name);
    return NULL;
}

// Define the main function
int main() {
    pthread_t threads[MAX_THREADS];
    thread_data_t thread_data[MAX_THREADS];
    int i;

    // Initialize the semaphore
    sem_init(&sem, 0, 0);

    // Create the threads
    for (i = 0; i < MAX_THREADS; i++) {
        thread_data[i].id = i + 1;
        thread_data[i].name = (char *) malloc(10);
        sprintf(thread_data[i].name, "Thread %d", i + 1);
        pthread_create(&threads[i], NULL, thread_function, &thread_data[i]);
    }

    // Wait for the threads to finish
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the semaphore
    sem_destroy(&sem);

    return 0;
}