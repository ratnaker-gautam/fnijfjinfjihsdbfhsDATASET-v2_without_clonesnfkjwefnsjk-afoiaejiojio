//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 100
#define MAX_TASK_NAME_LEN 20
#define MAX_TASK_COMMAND_LEN 80

// Task structure
typedef struct {
    char name[MAX_TASK_NAME_LEN];
    char command[MAX_TASK_COMMAND_LEN];
    int interval;
} Task;

// Task scheduler structure
typedef struct {
    Task tasks[MAX_TASKS];
    int numTasks;
} TaskScheduler;

// Initialize the task scheduler
void initializeScheduler(TaskScheduler* scheduler) {
    scheduler->numTasks = 0;
}

// Add a new task to the scheduler
void addTask(TaskScheduler* scheduler, char* name, char* command, int interval) {
    if (scheduler->numTasks >= MAX_TASKS) {
        printf("Error: Too many tasks.\n");
        return;
    }

    strncpy(scheduler->tasks[scheduler->numTasks].name, name, MAX_TASK_NAME_LEN);
    strncpy(scheduler->tasks[scheduler->numTasks].command, command, MAX_TASK_COMMAND_LEN);
    scheduler->tasks[scheduler->numTasks].interval = interval;

    scheduler->numTasks++;
}

// Run all tasks in the scheduler
void runTasks(TaskScheduler* scheduler) {
    time_t lastRunTime = time(NULL);

    while (1) {
        time_t currentTime = time(NULL);

        if (currentTime - lastRunTime >= scheduler->tasks[0].interval) {
            lastRunTime = currentTime;

            for (int i = 0; i < scheduler->numTasks; i++) {
                system(scheduler->tasks[i].command);
            }
        }

        usleep(100000); // Sleep for 100 milliseconds
    }
}

// Main function
int main() {
    TaskScheduler scheduler;
    initializeScheduler(&scheduler);

    addTask(&scheduler, "Task 1", "echo 'Hello, World!'", 5);
    addTask(&scheduler, "Task 2", "ls", 10);

    runTasks(&scheduler);

    return 0;
}