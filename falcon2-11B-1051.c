//Falcon2-11B DATASET v1.0 Category: Task Scheduler ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TASKS 10
#define MAX_ARGS 10
#define MAX_TIMEOUT 10

typedef struct {
    char task[MAX_ARGS];
    char args[MAX_ARGS];
    int timeout;
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int num_tasks;
} TaskScheduler;

void init_scheduler(TaskScheduler* scheduler) {
    scheduler->num_tasks = 0;
}

void add_task(TaskScheduler* scheduler, const char* task, const char* args, int timeout) {
    Task new_task;
    strncpy(new_task.task, task, MAX_ARGS);
    strncpy(new_task.args, args, MAX_ARGS);
    new_task.timeout = timeout;

    if (scheduler->num_tasks < MAX_TASKS) {
        scheduler->tasks[scheduler->num_tasks++] = new_task;
    } else {
        printf("Error: Maximum number of tasks reached.\n");
    }
}

void schedule_tasks(TaskScheduler* scheduler) {
    for (int i = 0; i < scheduler->num_tasks; i++) {
        printf("%s %s %d\n", scheduler->tasks[i].task, scheduler->tasks[i].args, scheduler->tasks[i].timeout);
    }
}

int main() {
    TaskScheduler scheduler;
    init_scheduler(&scheduler);

    add_task(&scheduler, "Clean room", "-d", 5);
    add_task(&scheduler, "Wash dishes", "-w", 3);
    add_task(&scheduler, "Feed cat", "-f", 2);
    add_task(&scheduler, "Walk dog", "-w", 30);

    schedule_tasks(&scheduler);

    return 0;
}