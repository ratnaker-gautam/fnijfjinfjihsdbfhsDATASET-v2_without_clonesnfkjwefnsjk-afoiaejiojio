//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

// Define the maximum number of threads
#define MAX_THREADS 10

// Define the semaphore
sem_t sem;

// Define the thread structure
struct thread_data {
    int id;
    int status;
};

// Define the thread function
void *thread_func(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    int i;

    // Initialize the thread data
    data->id = data->status = 0;

    // Start the thread
    for (i = 0; i < 100; i++) {
        printf("Thread %d is running...\n", data->id);
        sem_post(&sem);
        sem_wait(&sem);
    }

    // Exit the thread
    pthread_exit(0);
}

// Define the main function
int main() {
    pthread_t threads[MAX_THREADS];
    struct thread_data data[MAX_THREADS];
    int i, rc;

    // Initialize the semaphore
    sem_init(&sem, 0, 1);

    // Create the threads
    for (i = 0; i < MAX_THREADS; i++) {
        data[i].id = i + 1;
        data[i].status = 0;
        rc = pthread_create(&threads[i], NULL, thread_func, (void *) &data[i]);
        if (rc) {
            printf("Error: Unable to create thread %d, %s\n", i + 1, strerror(rc));
            exit(-1);
        }
    }

    // Join the threads
    for (i = 0; i < MAX_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: Unable to join thread %d, %s\n", i + 1, strerror(rc));
            exit(-1);
        }
    }

    // Destroy the semaphore
    sem_destroy(&sem);

    // Exit the program
    return 0;
}