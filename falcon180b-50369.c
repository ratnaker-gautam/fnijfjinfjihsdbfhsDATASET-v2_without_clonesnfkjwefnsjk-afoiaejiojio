//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the maximum number of threads
#define MAX_THREADS 10

// Define the mutex and condition variables
pthread_mutex_t mutex;
pthread_cond_t condition;

// Define the thread data structure
struct thread_data {
    int id;
    int count;
};

// Function to be executed by each thread
void *thread_function(void *data) {
    struct thread_data *thread_data = (struct thread_data *)data;
    int id = thread_data->id;
    int count = thread_data->count;

    // Lock the mutex before accessing shared resources
    pthread_mutex_lock(&mutex);

    // Wait for the previous thread to signal
    pthread_cond_wait(&condition, &mutex);

    // Print the thread ID and count
    printf("Thread %d: Count = %d\n", id, count);

    // Signal the next thread
    pthread_cond_signal(&condition);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    // Initialize the mutex and condition variables
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&condition, NULL);

    // Create an array of thread data structures
    struct thread_data threads[MAX_THREADS];

    // Initialize the thread data structures
    for (int i = 0; i < MAX_THREADS; i++) {
        threads[i].id = i + 1;
        threads[i].count = i + 1;
    }

    // Create the threads
    pthread_t threads_id[MAX_THREADS];
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads_id[i], NULL, thread_function, &threads[i]);
    }

    // Join the threads
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads_id[i], NULL);
    }

    // Destroy the mutex and condition variables
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&condition);

    return 0;
}