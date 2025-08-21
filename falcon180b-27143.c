//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the number of threads to create
#define NUM_THREADS 5

// Define the size of the shared buffer
#define BUF_SIZE 10

// Define the mutex and condition variable for synchronization
pthread_mutex_t mutex;
pthread_cond_t cond;

// Define the shared buffer variable
int shared_buf[BUF_SIZE];

// Define the thread data structure
struct thread_data {
    int id;
    int sum;
};

// Define the thread function
void *thread_func(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;

    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Wait for the condition variable to be signaled
    pthread_cond_wait(&cond, &mutex);

    // Add the thread's id to the shared buffer
    shared_buf[data->id] = data->id;

    // Signal the next thread
    pthread_cond_signal(&cond);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    // Return NULL to indicate success
    return NULL;
}

// Define the main function
int main() {
    int i;
    pthread_t threads[NUM_THREADS];
    struct thread_data data[NUM_THREADS];

    // Initialize the mutex and condition variable
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);

    // Create the threads
    for (i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
        data[i].sum = 0;
        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    // Wait for the threads to finish
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the contents of the shared buffer
    printf("Shared buffer contents:\n");
    for (i = 0; i < BUF_SIZE; i++) {
        if (shared_buf[i]!= 0) {
            printf("%d ", shared_buf[i]);
        }
    }
    printf("\n");

    // Clean up the synchronization objects
    pthread_cond_destroy(&cond);
    pthread_mutex_destroy(&mutex);

    // Return 0 to indicate success
    return 0;
}