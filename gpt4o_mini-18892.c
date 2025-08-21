//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

#define MAX_TASKS 10
#define TASK_NAME_LEN 50

typedef struct {
    char name[TASK_NAME_LEN];
    time_t time_to_run; // When the task should run
    int interval; // Interval in seconds for repeating tasks
    bool active; // Whether the task is active
} Task;

void execute_task(Task *task) {
    printf("Executing task: %s at %s", task->name, ctime(&(task->time_to_run)));
}

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
} TaskScheduler;

void init_scheduler(TaskScheduler *scheduler) {
    scheduler->count = 0;
}

bool add_task(TaskScheduler *scheduler, const char *task_name, int duration, int interval) {
    if (scheduler->count >= MAX_TASKS) {
        printf("Task limit reached.\n");
        return false;
    }
    
    Task *new_task = &scheduler->tasks[scheduler->count];
    strncpy(new_task->name, task_name, TASK_NAME_LEN);
    new_task->time_to_run = time(NULL) + duration;
    new_task->interval = interval;
    new_task->active = true;
    
    scheduler->count++;
    
    printf("Added task: %s to run at %s", task_name, ctime(&(new_task->time_to_run)));
    return true;
}

void check_and_run_tasks(TaskScheduler *scheduler) {
    time_t now = time(NULL);
    for (int i = 0; i < scheduler->count; i++) {
        Task *task = &scheduler->tasks[i];
        if (task->active && now >= task->time_to_run) {
            execute_task(task);
            task->time_to_run += task->interval; // Reschedule for interval
        }
    }
}

void start_scheduler(TaskScheduler *scheduler) {
    while (true) {
        check_and_run_tasks(scheduler);
        sleep(1); // Sleep to prevent busy waiting
    }
}

void signal_handler(int signum) {
    printf("\nExiting scheduler...\n");
    exit(0);
}

int main() {
    TaskScheduler scheduler;
    init_scheduler(&scheduler);

    signal(SIGINT, signal_handler); // Handle Ctrl+C for graceful exit

    // Add sample tasks
    add_task(&scheduler, "Task 1", 5, 10); // Runs once at 5 seconds, then every 10 seconds
    add_task(&scheduler, "Task 2", 3, 8);  // Runs once at 3 seconds, then every 8 seconds
    add_task(&scheduler, "Task 3", 7, 15); // Runs once at 7 seconds, then every 15 seconds

    printf("Scheduler started. Press Ctrl+C to exit.\n");
    
    start_scheduler(&scheduler); // Start the task scheduler

    return 0;
}