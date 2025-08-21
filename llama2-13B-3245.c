//LLAMA2-13B DATASET v1.0 Category: Task Scheduler ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TASKS 10
#define MAX_PRIORITY 3

// Structure to store task information
typedef struct {
    char name[50];
    int priority;
    int start_time;
    int end_time;
    void (*function)(void);
} task_t;

// Global variables to store task schedule
task_t tasks[MAX_TASKS];
int num_tasks;

// Function to schedule a task
void schedule_task(task_t *task) {
    // Check if the task is already scheduled
    for (int i = 0; i < num_tasks; i++) {
        if (tasks[i].name == task->name) {
            printf("Task already scheduled\n");
            return;
        }
    }

    // Add the task to the schedule
    tasks[num_tasks++] = *task;

    // Print the updated task schedule
    printf("Task schedule:\n");
    for (int i = 0; i < num_tasks; i++) {
        printf("%d. %s\n", i + 1, tasks[i].name);
    }
}

// Function to run the tasks
void run_tasks() {
    // Loop through the task schedule
    for (int i = 0; i < num_tasks; i++) {
        // Check if the task is due
        if (tasks[i].start_time <= time(NULL) && tasks[i].end_time > time(NULL)) {
            // Call the task function
            tasks[i].function();
        }
    }
}

int main() {
    // Initialize the task schedule
    for (int i = 0; i < MAX_TASKS; i++) {
        tasks[i].name[0] = '\0';
        tasks[i].priority = 0;
        tasks[i].start_time = 0;
        tasks[i].end_time = 0;
        tasks[i].function = NULL;
    }

    // Schedule some tasks
    task_t task1 = {"Task 1", 1, 10, 20, (void(*)())printf("Task 1 completed\n")};
    task_t task2 = {"Task 2", 2, 15, 30, (void(*)())printf("Task 2 completed\n")};
    task_t task3 = {"Task 3", 3, 20, 40, (void(*)())printf("Task 3 completed\n")};

    // Schedule the tasks
    schedule_task(&task1);
    schedule_task(&task2);
    schedule_task(&task3);

    // Run the tasks
    run_tasks();

    return 0;
}