//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_TASKS 10
#define TASK_NAME_LEN 64

typedef struct {
    char name[TASK_NAME_LEN];
    int delay; // Delay in seconds before execution
    int execution_time; // Time taken to execute in seconds
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
} TaskScheduler;

void initialize_scheduler(TaskScheduler* scheduler) {
    scheduler->count = 0;
}

void add_task(TaskScheduler* scheduler, const char* name, int delay, int execution_time) {
    if (scheduler->count < MAX_TASKS) {
        Task new_task;
        snprintf(new_task.name, TASK_NAME_LEN, "%s", name);
        new_task.delay = delay;
        new_task.execution_time = execution_time;
        
        scheduler->tasks[scheduler->count++] = new_task;
        printf("Task '%s' added with delay of %d seconds and execution time of %d seconds.\n",
               new_task.name, new_task.delay, new_task.execution_time);
    } else {
        printf("Task Scheduler is full! Could not add new task: %s\n", name);
    }
}

void execute_task(Task* task) {
    printf("Executing task: '%s'...\n", task->name);
    sleep(task->execution_time);
    printf("Task '%s' executed for %d seconds.\n", task->name, task->execution_time);
}

void run_scheduler(TaskScheduler* scheduler) {
    for (int i = 0; i < scheduler->count; i++) {
        Task* task = &scheduler->tasks[i];
        printf("Waiting for %d seconds before starting task: '%s'\n", task->delay, task->name);
        sleep(task->delay);
        execute_task(task);
    }
}

int main() {
    TaskScheduler scheduler;
    initialize_scheduler(&scheduler);
    
    // Add tasks to the scheduler
    add_task(&scheduler, "Task 1", 2, 3);
    add_task(&scheduler, "Task 2", 1, 4);
    add_task(&scheduler, "Task 3", 3, 2);
    add_task(&scheduler, "Task 4", 0, 5);
    add_task(&scheduler, "Task 5", 4, 1);
    
    printf("\n--- Starting Task Scheduler ---\n");
    run_scheduler(&scheduler);
    
    printf("\n--- All tasks completed! ---\n");
    return 0;
}