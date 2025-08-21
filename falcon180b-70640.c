//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the number of tasks
#define NUM_TASKS 5

// Define the task function prototype
void *task_function(void *param);

// Define the task structure
typedef struct {
    int id;
    char name[20];
    int priority;
} task_t;

// Define the task list
task_t tasks[NUM_TASKS] = {
    {1, "Task 1", 1},
    {2, "Task 2", 2},
    {3, "Task 3", 3},
    {4, "Task 4", 4},
    {5, "Task 5", 5}
};

// Define the task queue
int task_queue[NUM_TASKS];

// Define the task queue functions
void enqueue(int id) {
    int i;
    for (i = 0; i < NUM_TASKS; i++) {
        if (tasks[i].id == id) {
            tasks[i].priority = 1;
            task_queue[i] = 1;
            return;
        }
    }
}

int dequeue() {
    int i, min_id = 0;
    for (i = 0; i < NUM_TASKS; i++) {
        if (task_queue[i] == 1 && tasks[i].priority < tasks[min_id].priority) {
            min_id = i;
        }
    }
    task_queue[min_id] = 0;
    return min_id;
}

// Define the main function
int main() {
    int i, status;
    pthread_t threads[NUM_TASKS];

    // Create the threads
    for (i = 0; i < NUM_TASKS; i++) {
        status = pthread_create(&threads[i], NULL, task_function, (void *)&tasks[i]);
        if (status!= 0) {
            printf("Error creating thread %d\n", i + 1);
            exit(1);
        }
    }

    // Join the threads
    for (i = 0; i < NUM_TASKS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

// Define the task function
void *task_function(void *param) {
    int id = ((task_t *)param)->id;

    // Simulate some work
    printf("Task %d is running\n", id);
    sleep(1);

    // Signal completion
    printf("Task %d is complete\n", id);
    return NULL;
}