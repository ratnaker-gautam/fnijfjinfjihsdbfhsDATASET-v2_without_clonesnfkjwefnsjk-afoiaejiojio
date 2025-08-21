//LLAMA2-13B DATASET v1.0 Category: Task Scheduler ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_TASKS 10
#define TASK_PRIORITY 10

typedef struct {
    char name[50];
    int priority;
    void (*function)(void);
} task_t;

typedef struct {
    task_t tasks[MAX_TASKS];
    int cur_task;
    int next_task;
} scheduler_t;

void init_scheduler(scheduler_t *scheduler) {
    int i;

    for (i = 0; i < MAX_TASKS; i++) {
        scheduler->tasks[i].priority = TASK_PRIORITY;
        scheduler->tasks[i].function = NULL;
    }

    scheduler->cur_task = -1;
    scheduler->next_task = 0;
}

void add_task(scheduler_t *scheduler, char *name, int priority, void (*function)(void)) {
    int i;

    for (i = 0; i < MAX_TASKS; i++) {
        if (scheduler->tasks[i].name[0] == '\0') {
            break;
        }
    }

    if (i == MAX_TASKS) {
        printf("Error: Maximum number of tasks reached\n");
        return;
    }

    strcpy(scheduler->tasks[i].name, name);
    scheduler->tasks[i].priority = priority;
    scheduler->tasks[i].function = function;

    scheduler->next_task = i + 1;
}

void run_tasks(scheduler_t *scheduler) {
    int i;

    for (i = 0; i < scheduler->next_task; i++) {
        if (scheduler->tasks[i].function != NULL) {
            scheduler->tasks[i].function();
        }
    }
}

int main() {
    scheduler_t scheduler;

    init_scheduler(&scheduler);

    add_task(&scheduler, "Task 1", 5, printf("Task 1 completed\n"));
    add_task(&scheduler, "Task 2", 10, printf("Task 2 completed\n"));
    add_task(&scheduler, "Task 3", 5, printf("Task 3 completed\n"));

    run_tasks(&scheduler);

    return 0;
}