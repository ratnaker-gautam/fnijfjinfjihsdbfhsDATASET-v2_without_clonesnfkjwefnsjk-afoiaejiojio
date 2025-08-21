//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define NUM_THREADS 4

// A simple asynchronous task
typedef struct {
    int id;
    int delay;
} task_t;

// The thread function that executes a task
void *thread_func(void *arg) {
    task_t *task = (task_t *)arg;

    // Simulate some work by sleeping for a random amount of time
    sleep(task->delay);

    // Print a message to indicate that the task has completed
    printf("Task %d completed\n", task->id);

    return NULL;
}

int main() {
    // Create a thread pool
    pthread_t threads[NUM_THREADS];

    // Create a task queue
    task_t tasks[NUM_THREADS];

    // Initialize the tasks
    for (int i = 0; i < NUM_THREADS; i++) {
        tasks[i].id = i;
        tasks[i].delay = rand() % 5;
    }

    // Create the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &tasks[i]);
    }

    // Wait for the threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}