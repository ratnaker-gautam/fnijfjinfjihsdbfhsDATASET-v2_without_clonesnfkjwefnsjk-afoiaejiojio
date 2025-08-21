//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

// Define the maximum number of threads
#define MAX_THREADS 10

// Define the semaphore
sem_t mutex;

// Define the thread structure
struct thread_data {
    int id;
    char *message;
};

// Define the thread function
void *thread_function(void *param) {
    // Get the thread data
    struct thread_data *data = (struct thread_data *) param;

    // Print the message
    printf("Thread %d: %s\n", data->id, data->message);

    // Release the semaphore
    sem_post(&mutex);

    // Exit the thread
    return NULL;
}

// Define the main function
int main() {
    // Initialize the semaphore
    sem_init(&mutex, 0, 1);

    // Create the threads
    pthread_t threads[MAX_THREADS];
    struct thread_data data[MAX_THREADS];
    for (int i = 0; i < MAX_THREADS; i++) {
        data[i].id = i + 1;
        data[i].message = (char *) malloc(20);
        sprintf(data[i].message, "Thread %d", i + 1);

        // Create the thread
        pthread_create(&threads[i], NULL, thread_function, &data[i]);

        // Wait for the semaphore
        sem_wait(&mutex);
    }

    // Join the threads
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the semaphore
    sem_destroy(&mutex);

    // Exit the program
    return 0;
}