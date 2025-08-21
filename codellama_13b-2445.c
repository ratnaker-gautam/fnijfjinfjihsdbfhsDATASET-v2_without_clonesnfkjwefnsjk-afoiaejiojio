//Code Llama-13B DATASET v1.0 Category: Task Scheduler ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_TASKS 100
#define MAX_TASK_NAME_LEN 100

typedef struct task {
    char name[MAX_TASK_NAME_LEN];
    int priority;
    int execution_time;
} task_t;

typedef struct task_scheduler {
    task_t tasks[MAX_TASKS];
    int num_tasks;
    int next_task_idx;
} task_scheduler_t;

void init_task_scheduler(task_scheduler_t *scheduler) {
    scheduler->num_tasks = 0;
    scheduler->next_task_idx = 0;
}

void add_task(task_scheduler_t *scheduler, char *name, int priority, int execution_time) {
    if (scheduler->num_tasks < MAX_TASKS) {
        strcpy(scheduler->tasks[scheduler->num_tasks].name, name);
        scheduler->tasks[scheduler->num_tasks].priority = priority;
        scheduler->tasks[scheduler->num_tasks].execution_time = execution_time;
        scheduler->num_tasks++;
    }
}

void run_task(task_t *task) {
    printf("Running task: %s\n", task->name);
    sleep(task->execution_time);
    printf("Task completed: %s\n", task->name);
}

void run_scheduler(task_scheduler_t *scheduler) {
    int i;
    for (i = 0; i < scheduler->num_tasks; i++) {
        run_task(&scheduler->tasks[i]);
    }
}

int main() {
    task_scheduler_t scheduler;
    init_task_scheduler(&scheduler);
    add_task(&scheduler, "Task 1", 1, 5);
    add_task(&scheduler, "Task 2", 2, 3);
    add_task(&scheduler, "Task 3", 3, 10);
    run_scheduler(&scheduler);
    return 0;
}