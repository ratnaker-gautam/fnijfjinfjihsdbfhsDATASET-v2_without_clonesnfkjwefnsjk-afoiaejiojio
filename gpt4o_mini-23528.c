//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>

#define MAX_TASKS 10
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    int interval; // in seconds
    time_t next_run;
    bool active;
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int task_count;
} TaskScheduler;

void initialize_scheduler(TaskScheduler *scheduler) {
    scheduler->task_count = 0;
}

bool add_task(TaskScheduler *scheduler, const char *name, int interval) {
    if (scheduler->task_count < MAX_TASKS) {
        strncpy(scheduler->tasks[scheduler->task_count].name, name, NAME_LENGTH);
        scheduler->tasks[scheduler->task_count].interval = interval;
        scheduler->tasks[scheduler->task_count].next_run = time(NULL) + interval;
        scheduler->tasks[scheduler->task_count].active = true;
        scheduler->task_count++;
        return true;
    }
    return false;
}

void execute_task(Task *task) {
    printf("Executing Task: %s\n", task->name);
    // Simulate task execution time
    sleep(1);
    printf("Completed Task: %s\n", task->name);
}

void run_scheduler(TaskScheduler *scheduler) {
    while (true) {
        time_t current_time = time(NULL);
        for (int i = 0; i < scheduler->task_count; i++) {
            Task *task = &scheduler->tasks[i];
            if (task->active && current_time >= task->next_run) {
                execute_task(task);
                task->next_run = current_time + task->interval;
            }
        }
        sleep(1); // Prevent busy waiting
    }
}

void print_tasks(const TaskScheduler *scheduler) {
    printf("\nCurrent Tasks in Scheduler:\n");
    for (int i = 0; i < scheduler->task_count; i++) {
        Task task = scheduler->tasks[i];
        printf("Task Name: %s, Interval: %d seconds, Next Run: %s\n",
               task.name, task.interval, ctime(&task.next_run));
    }
    printf("\n");
}

int main() {
    TaskScheduler scheduler;
    initialize_scheduler(&scheduler);

    add_task(&scheduler, "Task 1 - Data Backup", 5);
    add_task(&scheduler, "Task 2 - Cleanup", 10);
    add_task(&scheduler, "Task 3 - Report Generation", 15);
    add_task(&scheduler, "Task 4 - Database Maintenance", 20);

    print_tasks(&scheduler);

    run_scheduler(&scheduler);

    return 0; // This line will never be reached due to infinite loop
}