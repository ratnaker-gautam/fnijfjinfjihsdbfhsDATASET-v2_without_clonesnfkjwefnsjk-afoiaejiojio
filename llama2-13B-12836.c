//LLAMA2-13B DATASET v1.0 Category: Task Scheduler ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_TASKS 5
#define MAX_DESCRIPTION_LEN 256
#define MAX_PRIORITY 10

typedef struct task {
    int pid;
    int priority;
    char description[MAX_DESCRIPTION_LEN];
} task_t;

typedef struct schedule {
    task_t tasks[MAX_TASKS];
    int next_task;
} schedule_t;

void init_schedule(schedule_t *schedule) {
    int i;

    for (i = 0; i < MAX_TASKS; i++) {
        schedule->tasks[i].pid = -1;
        schedule->tasks[i].priority = 0;
        strcpy(schedule->tasks[i].description, "No task");
    }

    schedule->next_task = 0;
}

void add_task(schedule_t *schedule, int priority, const char *description) {
    int i;

    for (i = 0; i < MAX_TASKS; i++) {
        if (schedule->tasks[i].pid == -1) {
            break;
        }
    }

    if (i == MAX_TASKS) {
        printf("Error: Maximum number of tasks reached\n");
        return;
    }

    schedule->tasks[i].priority = priority;
    strcpy(schedule->tasks[i].description, description);
    schedule->tasks[i].pid = getpid();
    schedule->next_task = i + 1;
}

void run_schedule(schedule_t *schedule) {
    int i;

    for (i = 0; i < schedule->next_task; i++) {
        if (schedule->tasks[i].pid == -1) {
            continue;
        }

        printf("Running task %d with priority %d and description %s\n",
               schedule->tasks[i].pid, schedule->tasks[i].priority,
               schedule->tasks[i].description);

        // Simulate task execution here
        sleep(schedule->tasks[i].priority * 100);
    }
}

int main() {
    schedule_t schedule;

    init_schedule(&schedule);

    add_task(&schedule, 5, "High priority task");
    add_task(&schedule, 3, "Medium priority task");
    add_task(&schedule, 1, "Low priority task");

    run_schedule(&schedule);

    return 0;
}