//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the maximum number of threads
#define MAX_THREADS 10

// Define the stack size for each thread
#define STACK_SIZE 4096

// Define the number of tasks to be performed
#define NUM_TASKS 50

// Define the mutex and condition variables
pthread_mutex_t mutex;
pthread_cond_t condition;

// Define the thread structure
struct thread_data {
    int id;
    int task_count;
};

// Function to be executed by each thread
void* thread_function(void* arg) {
    struct thread_data* data = (struct thread_data*) arg;
    int task_count = data->task_count;
    int id = data->id;

    for (int i = 0; i < task_count; i++) {
        printf("Thread %d is performing task %d\n", id, i);
    }

    pthread_mutex_lock(&mutex);
    pthread_cond_signal(&condition);
    pthread_mutex_unlock(&mutex);

    return NULL;
}

// Function to create and start the threads
void create_threads() {
    int thread_count = 0;
    pthread_t threads[MAX_THREADS];
    struct thread_data data[MAX_THREADS];

    // Create the mutex and condition variables
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&condition, NULL);

    // Create the threads
    while (thread_count < NUM_TASKS) {
        if (thread_count >= MAX_THREADS) {
            printf("Maximum number of threads reached\n");
            break;
        }

        data[thread_count].id = thread_count;
        data[thread_count].task_count = 1;

        int rc = pthread_create(&threads[thread_count], NULL, thread_function, &data[thread_count]);

        if (rc) {
            printf("Error creating thread: %s\n", strerror(rc));
        } else {
            thread_count++;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the mutex and condition variables
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&condition);
}

int main() {
    create_threads();

    return 0;
}