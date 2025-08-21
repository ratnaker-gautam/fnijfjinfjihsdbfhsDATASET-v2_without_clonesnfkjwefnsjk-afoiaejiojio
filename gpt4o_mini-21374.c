//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_TASKS 10
#define TASK_NAME_LENGTH 50

typedef enum {
    TASK_RUNNING,
    TASK_COMPLETED,
    TASK_FAILED
} TaskStatus;

typedef struct {
    char name[TASK_NAME_LENGTH];
    int duration; // duration in seconds
    TaskStatus status;
} Task;

Task taskList[MAX_TASKS];
int taskCount = 0;

void addTask(const char *name, int duration) {
    if (taskCount < MAX_TASKS) {
        strncpy(taskList[taskCount].name, name, TASK_NAME_LENGTH);
        taskList[taskCount].duration = duration;
        taskList[taskCount].status = TASK_RUNNING;
        taskCount++;
    } else {
        printf("Task list is full. Cannot add more tasks.\n");
    }
}

void printTasks() {
    printf("\nCurrent Tasks:\n");
    for (int i = 0; i < taskCount; i++) {
        printf("Task %d: %s | Duration: %d seconds | Status: %s\n",
               i + 1,
               taskList[i].name,
               taskList[i].duration,
               taskList[i].status == TASK_RUNNING ? "Running" :
               (taskList[i].status == TASK_COMPLETED ? "Completed" : "Failed"));
    }
    printf("\n");
}

void executeTask(Task *task) {
    printf("Starting task: %s\n", task->name);
    sleep(task->duration); // Simulate task execution
    task->status = TASK_COMPLETED;
    printf("Task %s completed successfully!\n", task->name);
}

void runTasks() {
    for (int i = 0; i < taskCount; i++) {
        if (taskList[i].status == TASK_RUNNING) {
            executeTask(&taskList[i]);
        }
    }
}

int main() {
    addTask("Task 1", 2);
    addTask("Task 2", 3);
    addTask("Task 3", 1);
    addTask("Task 4", 5);
    
    printTasks();
    
    printf("Executing tasks...\n");
    runTasks();
    
    printTasks();
    
    printf("All tasks executed!\n");
    return 0;
}