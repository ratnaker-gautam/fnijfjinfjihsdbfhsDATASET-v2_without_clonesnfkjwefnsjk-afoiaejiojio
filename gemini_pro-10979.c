//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

// Define the task structure
typedef struct task {
    int id;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int priority;
} task;

// Define the comparison function for sorting tasks by arrival time
int compare_arrival(const void *a, const void *b) {
    task *task1 = (task *)a;
    task *task2 = (task *)b;
    return task1->arrival_time - task2->arrival_time;
}

// Define the comparison function for sorting tasks by priority
int compare_priority(const void *a, const void *b) {
    task *task1 = (task *)a;
    task *task2 = (task *)b;
    return task2->priority - task1->priority;
}

// Define the function to simulate the execution of a task
void execute_task(task *task) {
    // Decrement the remaining time of the task
    task->remaining_time--;

    // Print the status of the task
    printf("Task %d is executing (%d remaining)\n", task->id, task->remaining_time);

    // If the task is finished, print a completion message
    if (task->remaining_time == 0) {
        printf("Task %d completed\n", task->id);
    }
}

// Define the function to simulate the task scheduler
void task_scheduler(task *tasks, int num_tasks) {
    // Initialize the current time
    int current_time = 0;

    // Sort the tasks by arrival time
    qsort(tasks, num_tasks, sizeof(task), compare_arrival);

    // While there are still tasks to execute
    while (1) {
        // Find the first task that has arrived and is not finished
        int i;
        for (i = 0; i < num_tasks; i++) {
            if (tasks[i].arrival_time <= current_time && tasks[i].remaining_time > 0) {
                break;
            }
        }

        // If there are no more tasks to execute, break out of the loop
        if (i == num_tasks) {
            break;
        }

        // Sort the tasks by priority
        qsort(tasks, num_tasks, sizeof(task), compare_priority);

        // Execute the task with the highest priority
        execute_task(&tasks[i]);

        // Increment the current time
        current_time++;
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an array of tasks
    task tasks[10];

    // Initialize the tasks
    for (int i = 0; i < 10; i++) {
        tasks[i].id = i + 1;
        tasks[i].arrival_time = rand() % 10;
        tasks[i].burst_time = rand() % 10 + 1;
        tasks[i].remaining_time = tasks[i].burst_time;
        tasks[i].priority = rand() % 10;
    }

    // Print the tasks
    printf("Tasks:\n");
    for (int i = 0; i < 10; i++) {
        printf("Task %d: arrival time = %d, burst time = %d, priority = %d\n",
            tasks[i].id, tasks[i].arrival_time, tasks[i].burst_time, tasks[i].priority);
    }

    // Schedule the tasks
    task_scheduler(tasks, 10);

    return 0;
}