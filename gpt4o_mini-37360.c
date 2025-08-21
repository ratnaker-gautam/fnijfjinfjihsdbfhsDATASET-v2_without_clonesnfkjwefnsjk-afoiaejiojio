//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
#include <string.h>

#define MAX_TASKS 10
#define TASK_NAME_LEN 50

typedef void (*TaskFunction)();

// Structure to represent a task
typedef struct {
    char name[TASK_NAME_LEN];
    TaskFunction function;
    int interval; // in seconds
    int nextRunTime; // absolute time for the next run
    int isActive;
} Task;

Task tasks[MAX_TASKS];
int taskCount = 0;

// Function to add a task
void addTask(const char *name, TaskFunction function, int interval) {
    if (taskCount < MAX_TASKS) {
        strncpy(tasks[taskCount].name, name, TASK_NAME_LEN);
        tasks[taskCount].function = function;
        tasks[taskCount].interval = interval;
        tasks[taskCount].nextRunTime = time(NULL) + interval;
        tasks[taskCount].isActive = 1;
        taskCount++;
        printf("Task \"%s\" added with a %d second interval!\n", name, interval);
    } else {
        printf("Task limit reached! Cannot add more tasks.\n");
    }
}

// Function to remove a task
void removeTask(const char *name) {
    for (int i = 0; i < taskCount; i++) {
        if (strcmp(tasks[i].name, name) == 0) {
            tasks[i] = tasks[taskCount - 1]; // Replace with last task
            taskCount--;
            printf("Task \"%s\" removed!\n", name);
            return;
        }
    }
    printf("Task \"%s\" not found!\n", name);
}

// Sample task functions
void taskA() {
    printf("Task A is executing! Time: %ld\n", time(NULL));
}

void taskB() {
    printf("Task B is executing! Time: %ld\n", time(NULL));
}

// Function to run the scheduled tasks
void runTasks() {
    while (1) {
        time_t currentTime = time(NULL);
        
        for (int i = 0; i < taskCount; i++) {
            if (tasks[i].isActive && currentTime >= tasks[i].nextRunTime) {
                tasks[i].function();
                tasks[i].nextRunTime = currentTime + tasks[i].interval; // Update next run time
            }
        }
        
        sleep(1); // Avoid busy waiting
    }
}

// Function to handle SIGINT signal (Ctrl+C)
void handleSignal(int signal) {
    if (signal == SIGINT) {
        printf("\nScheduler stopped! Cleaning up...\n");
        exit(0);
    }
}

// Main function
int main() {
    signal(SIGINT, handleSignal); // Set up signal handling

    // Adding some tasks to the scheduler
    addTask("Task A", taskA, 3); // Execute every 3 seconds
    addTask("Task B", taskB, 5); // Execute every 5 seconds

    // Start running the tasks
    printf("Starting task scheduler...\n");
    runTasks();

    return 0;
}