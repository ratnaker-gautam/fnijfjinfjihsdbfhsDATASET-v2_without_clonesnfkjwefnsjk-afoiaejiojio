//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

// A custom data structure to represent a task
typedef struct {
    int task_id;
    int arrival_time;
    int execution_time;
} Task;

// Define the maximum number of tasks supported by the scheduler
#define MAX_TASKS 10

// Define the maximum time slice (in milliseconds) for each task
#define TIME_SLICE 100

// Global variables to keep track of the current time and the running task
int current_time = 0;
int running_task = -1;

// Mutex to protect access to the global variables
pthread_mutex_t mutex;

// Thread function for each task
void* task_thread(void* arg) {
    Task* task = (Task*) arg;

    // Wait until the task's arrival time
    while (current_time < task->arrival_time) {
        // Sleep for 1 millisecond
        usleep(1000);
    }

    // Acquire the mutex lock
    pthread_mutex_lock(&mutex);

    // Check if the task is still scheduled to run
    if (running_task == task->task_id) {
        // Run the task for one time slice (or until it completes)
        while (task->execution_time > 0 && current_time < task->arrival_time + task->execution_time) {
            // Update the current time
            current_time++;

            // Decrement the task's execution time
            task->execution_time--;

            // Sleep for 1 millisecond
            usleep(1000);
        }

        // Release the mutex lock
        pthread_mutex_unlock(&mutex);
    }

    // Exit the thread
    pthread_exit(NULL);
}

int main() {
    // Initialize the mutex lock
    pthread_mutex_init(&mutex, NULL);

    // Create an array of tasks
    Task tasks[MAX_TASKS] = {
        {1, 0, 5},
        {2, 3, 2},
        {3, 5, 4},
        {4, 8, 1},
        {5, 10, 3}
    };

    // Create a thread for each task
    pthread_t threads[MAX_TASKS];
    for (int i = 0; i < MAX_TASKS; i++) {
        pthread_create(&threads[i], NULL, task_thread, (void*) &tasks[i]);
    }

    // Wait for all tasks to complete
    for (int i = 0; i < MAX_TASKS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the mutex lock
    pthread_mutex_destroy(&mutex);

    return 0;
}