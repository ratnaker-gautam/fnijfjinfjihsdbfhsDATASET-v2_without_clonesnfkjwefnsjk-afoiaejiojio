//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_THREADS 5
#define MAX_COUNT 10

// Structure to hold data for each thread
typedef struct {
    int thread_id;
    int *shared_resource;
    pthread_mutex_t *mutex;
} thread_data_t;

// Function for each thread to execute
void *thread_function(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;
    int id = data->thread_id;
    int count = 0;

    while (count < MAX_COUNT) {
        pthread_mutex_lock(data->mutex);
        (*(data->shared_resource))++;
        printf("Thread %d incremented shared resource to %d\n", id, *(data->shared_resource));
        pthread_mutex_unlock(data->mutex);
        count++;
        sleep(rand() % 3); // Random sleep for a while to mimic work
    }

    printf("Thread %d finished execution.\n", id);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];
    int shared_resource = 0;
    pthread_mutex_t mutex;

    // Initialize mutex
    if (pthread_mutex_init(&mutex, NULL) != 0) {
        printf("Mutex initialization failed\n");
        return 1;
    }

    srand(time(NULL));

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i + 1; // Thread IDs start from 1
        thread_data[i].shared_resource = &shared_resource;
        thread_data[i].mutex = &mutex;

        if (pthread_create(&threads[i], NULL, thread_function, (void *)&thread_data[i]) != 0) {
            printf("Error creating thread %d\n", i + 1);
            return 1;
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the mutex
    pthread_mutex_destroy(&mutex);
    printf("Final value of shared resource: %d\n", shared_resource);
    return 0;
}