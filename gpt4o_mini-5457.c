//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_TASKS 10
#define TASK_NAME_LEN 50

typedef struct {
    char name[TASK_NAME_LEN];
    int priority;
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
} TaskScheduler;

void initScheduler(TaskScheduler *scheduler) {
    scheduler->count = 0;
}

void addTask(TaskScheduler *scheduler, const char *name, int priority) {
    if (scheduler->count >= MAX_TASKS) {
        printf("Task Scheduler full!\n");
        return;
    }
    strncpy(scheduler->tasks[scheduler->count].name, name, TASK_NAME_LEN);
    scheduler->tasks[scheduler->count].priority = priority;
    scheduler->count++;
}

void removeTask(TaskScheduler *scheduler, const char *name) {
    for (int i = 0; i < scheduler->count; i++) {
        if (strcmp(scheduler->tasks[i].name, name) == 0) {
            scheduler->tasks[i] = scheduler->tasks[scheduler->count - 1];
            scheduler->count--;
            printf("Removed task: %s\n", name);
            return;
        }
    }
    printf("Task %s not found!\n", name);
}

void executeTask(Task *task) {
    printf("Executing task: %s with priority %d\n", task->name, task->priority);
    // Simulate task execution
    sleep(1);
}

int compareTasks(const void *a, const void *b) {
    return ((Task *)b)->priority - ((Task *)a)->priority; // Highest priority first
}

void executeTasks(TaskScheduler *scheduler) {
    if (scheduler->count == 0) {
        printf("No tasks to execute.\n");
        return;
    }
    
    qsort(scheduler->tasks, scheduler->count, sizeof(Task), compareTasks);
    
    for (int i = 0; i < scheduler->count; i++) {
        executeTask(&scheduler->tasks[i]);
    }
}

void displayTasks(TaskScheduler *scheduler) {
    if (scheduler->count == 0) {
        printf("No tasks scheduled.\n");
        return;
    }

    printf("Scheduled tasks:\n");
    for (int i = 0; i < scheduler->count; i++) {
        printf("Task %d: %s (Priority: %d)\n", i + 1, scheduler->tasks[i].name, scheduler->tasks[i].priority);
    }
}

int main() {
    TaskScheduler scheduler;
    initScheduler(&scheduler);
    
    addTask(&scheduler, "Task A", 2);
    addTask(&scheduler, "Task B", 5);
    addTask(&scheduler, "Task C", 1);
    
    displayTasks(&scheduler);
    
    executeTasks(&scheduler);
    
    removeTask(&scheduler, "Task B");
    displayTasks(&scheduler);
    
    addTask(&scheduler, "Task D", 3);
    displayTasks(&scheduler);
    
    executeTasks(&scheduler);
    
    return 0;
}