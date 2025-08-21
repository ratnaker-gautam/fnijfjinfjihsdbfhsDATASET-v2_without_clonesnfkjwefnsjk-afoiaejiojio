//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#define MAX_TASKS 100
#define TASK_NAME_LENGTH 50

typedef struct {
    char name[TASK_NAME_LENGTH];
    time_t start_time;
    int duration; // in seconds
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
} TaskScheduler;

void add_task(TaskScheduler *scheduler, const char* name, int duration){
    if (scheduler->count >= MAX_TASKS) {
        printf("Unable to add task: Maximum task limit reached.\n");
        return;
    }
    strncpy(scheduler->tasks[scheduler->count].name, name, TASK_NAME_LENGTH);
    scheduler->tasks[scheduler->count].start_time = time(NULL);
    scheduler->tasks[scheduler->count].duration = duration;
    scheduler->count++;
    printf("Task added: %s, Duration: %d seconds.\n", name, duration);
}

void display_tasks(const TaskScheduler *scheduler) {
    if (scheduler->count == 0) {
        printf("No tasks scheduled.\n");
        return;
    }
    printf("\nScheduled Tasks:\n");
    for (int i = 0; i < scheduler->count; i++) {
        printf("Task %d - Name: %s, Start Time: %sDuration: %d seconds\n", 
               i+1, 
               scheduler->tasks[i].name, 
               ctime(&scheduler->tasks[i].start_time), 
               scheduler->tasks[i].duration);
    }
}

void execute_tasks(TaskScheduler *scheduler) {
    time_t current_time;

    while (scheduler->count > 0) {
        current_time = time(NULL);
        for (int i = 0; i < scheduler->count; i++) {
            if (difftime(current_time, scheduler->tasks[i].start_time) >= scheduler->tasks[i].duration) {
                printf("Executing Task: %s\n", scheduler->tasks[i].name);
                sleep(1); // Simulating task execution time of 1 second
                printf("Task %s completed!\n", scheduler->tasks[i].name);
                // Remove task by shifting the rest of the tasks
                for (int j = i; j < scheduler->count - 1; j++) {
                    scheduler->tasks[j] = scheduler->tasks[j + 1];
                }
                scheduler->count--;
                i--; // Adjust index after removal
            }
        }
        sleep(1); // Sleep to avoid busy waiting
    }
}

int main() {
    TaskScheduler scheduler = {0}; // Initialize the task scheduler
    
    // Adding some tasks
    add_task(&scheduler, "Task 1", 5);
    add_task(&scheduler, "Task 2", 10);
    add_task(&scheduler, "Task 3", 3);
    
    // Display all tasks
    display_tasks(&scheduler);
    
    // Execute tasks in scheduler
    printf("Starting task execution...\n");
    execute_tasks(&scheduler);
    
    printf("All tasks completed!\n");
    return 0;
}