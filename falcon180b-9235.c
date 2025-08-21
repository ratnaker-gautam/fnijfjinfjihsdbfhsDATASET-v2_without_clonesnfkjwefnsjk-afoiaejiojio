//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the number of tasks
#define NUM_TASKS 5

// Define the task function prototype
void* task_function(void* arg);

// Define the task structure
struct task {
    pthread_t thread_id;
    int task_id;
    int priority;
};

// Define the task array
struct task tasks[NUM_TASKS];

// Define the main function
int main() {
    // Initialize the task array
    for (int i = 0; i < NUM_TASKS; i++) {
        tasks[i].task_id = i + 1;
        tasks[i].priority = i + 1;
    }

    // Create the tasks
    for (int i = 0; i < NUM_TASKS; i++) {
        pthread_create(&tasks[i].thread_id, NULL, task_function, (void*)&tasks[i]);
    }

    // Join the tasks
    for (int i = 0; i < NUM_TASKS; i++) {
        pthread_join(tasks[i].thread_id, NULL);
    }

    return 0;
}

// Define the task function
void* task_function(void* arg) {
    struct task* task = (struct task*)arg;

    // Sleep for a random amount of time
    int sleep_time = rand() % 5;
    sleep(sleep_time);

    // Print the task ID and priority
    printf("Task %d with priority %d completed.\n", task->task_id, task->priority);

    return NULL;
}