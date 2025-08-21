//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_TASKS 10
#define TASK_NAME_LEN 30

typedef struct {
    char name[TASK_NAME_LEN];
    int interval; // Interval in seconds
    int remaining_time; // Remaining time before next execution
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int task_count;
} TaskScheduler;

void init_scheduler(TaskScheduler *scheduler) {
    scheduler->task_count = 0;
}

int add_task(TaskScheduler *scheduler, const char *name, int interval) {
    if (scheduler->task_count >= MAX_TASKS) {
        printf("Task limit reached. Cannot add more tasks.\n");
        return -1;
    }
    strncpy(scheduler->tasks[scheduler->task_count].name, name, TASK_NAME_LEN);
    scheduler->tasks[scheduler->task_count].interval = interval;
    scheduler->tasks[scheduler->task_count].remaining_time = interval;
    scheduler->task_count++;
    return 0;
}

void update_tasks(TaskScheduler *scheduler) {
    time_t current_time = time(NULL);
    for (int i = 0; i < scheduler->task_count; i++) {
        Task *task = &scheduler->tasks[i];
        task->remaining_time -= 1; // Assuming this function is called once per second
        if (task->remaining_time <= 0) {
            printf("Executing task: %s\n", task->name);
            // Reset remaining time
            task->remaining_time = task->interval;
        }
    }
}

void display_tasks(const TaskScheduler *scheduler) {
    printf("Current Tasks:\n");
    for (int i = 0; i < scheduler->task_count; i++) {
        const Task *task = &scheduler->tasks[i];
        printf("Task Name: %s, Interval: %d seconds, Remaining Time: %d seconds\n",
               task->name, task->interval, task->remaining_time);
    }
}

void run_scheduler(TaskScheduler *scheduler) {
    while (1) {
        update_tasks(scheduler);
        display_tasks(scheduler);
        sleep(1); // Sleep for 1 second
    }
}

int main(int argc, char *argv[]) {
    TaskScheduler scheduler;
    init_scheduler(&scheduler);

    add_task(&scheduler, "Task1", 3);
    add_task(&scheduler, "Task2", 5);
    add_task(&scheduler, "Task3", 2);

    run_scheduler(&scheduler);
    
    return 0;
}