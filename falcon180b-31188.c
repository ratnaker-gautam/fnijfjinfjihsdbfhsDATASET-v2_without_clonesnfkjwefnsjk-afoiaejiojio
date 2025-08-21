//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_TASKS 10
#define MAX_PRIORITY 10
#define MAX_TASK_NAME 100

// Define the structure of a task
typedef struct {
    char name[MAX_TASK_NAME];
    int (*function)();
    int priority;
    time_t start_time;
    time_t end_time;
} Task;

// Define the task scheduler
typedef struct {
    Task tasks[MAX_TASKS];
    int num_tasks;
} Scheduler;

// Function to add a task to the scheduler
void add_task(Scheduler* scheduler, char* name, int (*function)(), int priority, time_t start_time, time_t end_time) {
    if (scheduler->num_tasks >= MAX_TASKS) {
        printf("Error: Task scheduler is full.\n");
        return;
    }

    strcpy(scheduler->tasks[scheduler->num_tasks].name, name);
    scheduler->tasks[scheduler->num_tasks].function = function;
    scheduler->tasks[scheduler->num_tasks].priority = priority;
    scheduler->tasks[scheduler->num_tasks].start_time = start_time;
    scheduler->tasks[scheduler->num_tasks].end_time = end_time;

    scheduler->num_tasks++;
}

// Function to schedule tasks based on priority
void schedule_tasks(Scheduler* scheduler) {
    time_t current_time = time(NULL);

    for (int i = 0; i < scheduler->num_tasks; i++) {
        if (current_time >= scheduler->tasks[i].start_time && current_time <= scheduler->tasks[i].end_time) {
            if (scheduler->tasks[i].priority > 0) {
                printf("Scheduling task '%s' with priority %d.\n", scheduler->tasks[i].name, scheduler->tasks[i].priority);
                (*scheduler->tasks[i].function)();
            }
        }
    }
}

// Example tasks
void task1() {
    printf("Task 1 executed.\n");
}

void task2() {
    printf("Task 2 executed.\n");
}

void task3() {
    printf("Task 3 executed.\n");
}

int main() {
    Scheduler scheduler;
    scheduler.num_tasks = 0;

    // Add tasks to the scheduler
    add_task(&scheduler, "Task 1", task1, 5, 0, 0);
    add_task(&scheduler, "Task 2", task2, 3, 0, 0);
    add_task(&scheduler, "Task 3", task3, 7, 0, 0);

    // Schedule tasks
    schedule_tasks(&scheduler);

    return 0;
}