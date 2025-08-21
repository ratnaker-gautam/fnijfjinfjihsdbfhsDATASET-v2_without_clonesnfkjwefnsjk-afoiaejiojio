//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>

#define MAX_TASKS 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    time_t start_time;
    int duration; // duration in seconds
    int remaining_time;
    int is_completed;
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int task_count;
} Scheduler;

void initialize_scheduler(Scheduler *scheduler) {
    scheduler->task_count = 0;
}

void add_task(Scheduler *scheduler, const char *name, int duration) {
    if (scheduler->task_count < MAX_TASKS) {
        Task *task = &scheduler->tasks[scheduler->task_count++];
        strncpy(task->name, name, MAX_NAME_LENGTH);
        task->start_time = time(NULL);
        task->duration = duration;
        task->remaining_time = duration;
        task->is_completed = 0;
        printf("Added task: %s with duration: %d seconds\n", name, duration);
    } else {
        printf("Task limit reached! Cannot add more tasks.\n");
    }
}

void update_tasks(Scheduler *scheduler) {
    time_t current_time = time(NULL);
    for (int i = 0; i < scheduler->task_count; ++i) {
        Task *task = &scheduler->tasks[i];
        if (!task->is_completed) {
            task->remaining_time = task->duration - (current_time - task->start_time);
            if (task->remaining_time <= 0) {
                task->is_completed = 1;
                printf("Task '%s' completed.\n", task->name);
            }
        }
    }
}

void display_tasks(const Scheduler *scheduler) {
    printf("\nCurrent Tasks Summary:\n");
    for (int i = 0; i < scheduler->task_count; ++i) {
        const Task *task = &scheduler->tasks[i];
        printf("Task: %s | Remaining Time: %d seconds | Status: %s\n",
               task->name, task->remaining_time,
               task->is_completed ? "Completed" : "In Progress");
    }
}

void display_statistics(const Scheduler *scheduler) {
    int completed_tasks = 0;
    int total_tasks = scheduler->task_count;

    for (int i = 0; i < total_tasks; ++i) {
        if (scheduler->tasks[i].is_completed) {
            completed_tasks++;
        }
    }

    printf("\nTask Statistics:\n");
    printf("Total Tasks: %d\n", total_tasks);
    printf("Completed Tasks: %d\n", completed_tasks);
    printf("Pending Tasks: %d\n", total_tasks - completed_tasks);
}

int main() {
    Scheduler my_scheduler;
    initialize_scheduler(&my_scheduler);

    add_task(&my_scheduler, "Task 1", 5);
    add_task(&my_scheduler, "Task 2", 10);
    add_task(&my_scheduler, "Task 3", 3);
    
    while (1) {
        update_tasks(&my_scheduler);
        display_tasks(&my_scheduler);
        display_statistics(&my_scheduler);
        
        if (my_scheduler.task_count == 0 || 
            (my_scheduler.tasks[0].is_completed && my_scheduler.tasks[1].is_completed && my_scheduler.tasks[2].is_completed)) {
            break;
        }

        sleep(1); // Sleep for 1 second before the next update
    }

    printf("All tasks have been processed. Exiting scheduler.\n");
    return 0;
}