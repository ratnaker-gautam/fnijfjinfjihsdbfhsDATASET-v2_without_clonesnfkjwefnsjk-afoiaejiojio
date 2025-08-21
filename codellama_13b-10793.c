//Code Llama-13B DATASET v1.0 Category: Task Scheduler ; Style: inquisitive
/*
 * C Task Scheduler Example Program
 *
 * This program demonstrates how to create a simple task scheduler
 * that can be used to schedule tasks at specific times and
 * intervals.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>

#define TASK_MAX 10

// Structure to hold task information
typedef struct {
    int id;
    time_t time;
    char *name;
} task_t;

// Function to add a task to the scheduler
void add_task(task_t *tasks, int *num_tasks, task_t new_task) {
    tasks[*num_tasks] = new_task;
    (*num_tasks)++;
}

// Function to remove a task from the scheduler
void remove_task(task_t *tasks, int *num_tasks, int task_id) {
    for (int i = 0; i < *num_tasks; i++) {
        if (tasks[i].id == task_id) {
            tasks[i] = tasks[*num_tasks - 1];
            (*num_tasks)--;
            break;
        }
    }
}

// Function to get the current time
time_t get_current_time() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec;
}

// Function to run the task scheduler
void run_scheduler(task_t *tasks, int num_tasks) {
    while (1) {
        // Get the current time
        time_t current_time = get_current_time();

        // Iterate over all tasks
        for (int i = 0; i < num_tasks; i++) {
            // Check if the task is due to be run
            if (tasks[i].time <= current_time) {
                // Run the task
                printf("Running task %d: %s\n", tasks[i].id, tasks[i].name);

                // Remove the task from the scheduler
                remove_task(tasks, &num_tasks, tasks[i].id);

                // Break from the loop to avoid running the same task multiple times
                break;
            }
        }

        // Sleep for 1 second
        sleep(1);
    }
}

int main() {
    // Create an array to hold tasks
    task_t tasks[TASK_MAX];
    int num_tasks = 0;

    // Add some tasks to the scheduler
    add_task(tasks, &num_tasks, (task_t){1, 10, "Task 1"});
    add_task(tasks, &num_tasks, (task_t){2, 20, "Task 2"});
    add_task(tasks, &num_tasks, (task_t){3, 30, "Task 3"});

    // Run the scheduler
    run_scheduler(tasks, num_tasks);

    return 0;
}