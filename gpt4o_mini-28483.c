//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_TASKS 10
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    int priority;
    int duration; // in seconds
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
} TaskScheduler;

void initializeScheduler(TaskScheduler *scheduler) {
    scheduler->count = 0;
}

void addTask(TaskScheduler *scheduler, const char *name, int priority, int duration) {
    if (scheduler->count < MAX_TASKS) {
        Task newTask;
        strncpy(newTask.name, name, NAME_LENGTH);
        newTask.priority = priority;
        newTask.duration = duration;

        scheduler->tasks[scheduler->count++] = newTask;
        printf("Added Task: %s with Priority: %d, Duration: %d seconds.\n", 
                newTask.name, newTask.priority, newTask.duration);
    } else {
        printf("Task Scheduler is full! Cannot add more tasks.\n");
    }
}

void sortTasks(TaskScheduler *scheduler) {
    for (int i = 0; i < scheduler->count - 1; i++) {
        for (int j = 0; j < scheduler->count - i - 1; j++) {
            if (scheduler->tasks[j].priority > scheduler->tasks[j + 1].priority) {
                Task temp = scheduler->tasks[j];
                scheduler->tasks[j] = scheduler->tasks[j + 1];
                scheduler->tasks[j + 1] = temp;
            }
        }
    }
}

void executeTasks(TaskScheduler *scheduler) {
    printf("\nExecuting Tasks in order of priority:\n");
    for (int i = 0; i < scheduler->count; i++) {
        Task task = scheduler->tasks[i];
        printf("Executing Task: %s (Priority: %d)\n", task.name, task.priority);
        sleep(task.duration);
        printf("Finished Task: %s\n", task.name);
    }
}

void viewTasks(const TaskScheduler *scheduler) {
    printf("\nScheduled Tasks:\n");
    for (int i = 0; i < scheduler->count; i++) {
        Task task = scheduler->tasks[i];
        printf("Task %d: %s | Priority: %d | Duration: %d seconds\n", 
                i + 1, task.name, task.priority, task.duration);
    }
}

int main() {
    TaskScheduler scheduler;
    initializeScheduler(&scheduler);

    addTask(&scheduler, "Feed the cat", 3, 2);
    addTask(&scheduler, "Do laundry", 1, 5);
    addTask(&scheduler, "Grocery shopping", 2, 10);
    addTask(&scheduler, "Write a novel", 4, 7);
    addTask(&scheduler, "Walk the dog", 5, 6);

    viewTasks(&scheduler);
    sortTasks(&scheduler);
    executeTasks(&scheduler);

    return 0;
}