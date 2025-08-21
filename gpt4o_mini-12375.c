//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_TASKS 10
#define TASK_NAME_LEN 50
#define DATE_LEN 20

typedef struct {
    char name[TASK_NAME_LEN];
    time_t scheduled_time;
    int priority;
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
} TaskScheduler;

void initialize_scheduler(TaskScheduler *scheduler) {
    scheduler->count = 0;
}

void add_task(TaskScheduler *scheduler, const char *name, time_t time, int priority) {
    if (scheduler->count < MAX_TASKS) {
        strncpy(scheduler->tasks[scheduler->count].name, name, TASK_NAME_LEN);
        scheduler->tasks[scheduler->count].scheduled_time = time;
        scheduler->tasks[scheduler->count].priority = priority;
        scheduler->count++;
        printf("Task added: %s at %s with priority %d\n", name, ctime(&time), priority);
    } else {
        printf("Task Scheduler is full. Can't add more tasks.\n");
    }
}

void display_tasks(TaskScheduler *scheduler) {
    printf("\nScheduled Tasks:\n");
    for (int i = 0; i < scheduler->count; i++) {
        printf("Task Name: %s | Scheduled Time: %s | Priority: %d\n",
               scheduler->tasks[i].name,
               ctime(&scheduler->tasks[i].scheduled_time),
               scheduler->tasks[i].priority);
    }
}

void execute_tasks(TaskScheduler *scheduler) {
    time_t current_time;
    current_time = time(NULL);
    printf("\nExecuting tasks:\n");
    
    for (int i = 0; i < scheduler->count; i++) {
        if (difftime(current_time, scheduler->tasks[i].scheduled_time) >= 0) {
            printf("Executing Task: %s\n", scheduler->tasks[i].name);
            // For simulation purposes, we simply print the task execution.
            // In real-world, we might call a function here to run the task.
        }
    }
}

void clear_tasks(TaskScheduler *scheduler) {
    scheduler->count = 0;
    printf("All tasks cleared from the scheduler.\n");
}

time_t parse_date(const char *date) {
    struct tm tm;
    strptime(date, "%Y-%m-%d %H:%M:%S", &tm);
    return mktime(&tm);
}

int main() {
    TaskScheduler scheduler;
    initialize_scheduler(&scheduler);

    add_task(&scheduler, "Task 1", parse_date("2023-10-10 14:00:00"), 1);
    add_task(&scheduler, "Task 2", parse_date("2023-10-10 14:05:00"), 2);
    add_task(&scheduler, "Task 3", parse_date("2023-10-10 14:10:00"), 3);
    
    sleep(5); // Simulate a delay for tasks

    display_tasks(&scheduler);
    execute_tasks(&scheduler);
    clear_tasks(&scheduler);
    
    return 0;
}