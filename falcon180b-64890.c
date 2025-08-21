//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_TASKS 10
#define STACK_SIZE 1024

// Define the task function
void *task_function(void *param) {
    int id = *((int *) param);
    printf("Task %d started\n", id);

    // Simulate some work
    for (int i = 0; i < 1000000; i++) {
        int a = i * 2;
    }

    printf("Task %d finished\n", id);
    return NULL;
}

// Define the thread function
void *thread_function(void *param) {
    int id = *((int *) param);
    printf("Thread %d started\n", id);

    // Create a task for this thread
    pthread_t task_id;
    pthread_create(&task_id, NULL, task_function, &id);

    // Wait for the task to finish
    pthread_join(task_id, NULL);

    printf("Thread %d finished\n", id);
    return NULL;
}

int main() {
    pthread_t threads[NUM_TASKS];
    int ids[NUM_TASKS] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

    // Create threads
    for (int i = 0; i < NUM_TASKS; i++) {
        pthread_create(&threads[i], NULL, thread_function, &ids[i]);
    }

    // Wait for threads to finish
    for (int i = 0; i < NUM_TASKS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}