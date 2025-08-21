//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 10
#define TASK_NAME_LENGTH 50

typedef struct Task {
    char name[TASK_NAME_LENGTH];
    int duration; // duration in seconds
} Task;

typedef struct TaskScheduler {
    Task tasks[MAX_TASKS];
    int taskCount;
} TaskScheduler;

// Function to initialize the Task Scheduler
void initScheduler(TaskScheduler *scheduler) {
    scheduler->taskCount = 0;
}

// Function to add a task to the scheduler
void addTask(TaskScheduler *scheduler, const char *name, int duration) {
    if (scheduler->taskCount < MAX_TASKS) {
        strncpy(scheduler->tasks[scheduler->taskCount].name, name, TASK_NAME_LENGTH);
        scheduler->tasks[scheduler->taskCount].duration = duration;
        scheduler->taskCount++;
        printf("Task '%s' added with duration %d seconds.\n", name, duration);
    } else {
        printf("Scheduler is full! Cannot add more tasks.\n");
    }
}

// Recursive function to run tasks
void runTasks(TaskScheduler *scheduler, int index) {
    if (index >= scheduler->taskCount) {
        printf("All tasks have been executed.\n");
        return;
    }

    printf("Running task: '%s' for %d seconds...\n", scheduler->tasks[index].name, scheduler->tasks[index].duration);
    // Simulating the task duration with sleep
    sleep(scheduler->tasks[index].duration);
    printf("Task '%s' completed.\n", scheduler->tasks[index].name);

    // Recursive call to run the next task
    runTasks(scheduler, index + 1);
}

// Function to display all tasks
void displayTasks(const TaskScheduler *scheduler) {
    if (scheduler->taskCount == 0) {
        printf("No tasks scheduled.\n");
        return;
    }

    printf("Scheduled Tasks:\n");
    for (int i = 0; i < scheduler->taskCount; i++) {
        printf("Task %d: '%s' - Duration: %d seconds\n", i + 1, scheduler->tasks[i].name, scheduler->tasks[i].duration);
    }
}

// Main function
int main() {
    TaskScheduler scheduler;
    initScheduler(&scheduler);

    addTask(&scheduler, "Task 1", 2);
    addTask(&scheduler, "Task 2", 4);
    addTask(&scheduler, "Task 3", 3);

    displayTasks(&scheduler);

    runTasks(&scheduler, 0); // Start running tasks from index 0

    return 0;
}