//LLAMA2-13B DATASET v1.0 Category: Task Scheduler ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sched.h>

#define MAX_TASKS 5
#define MAX_DESCRIPTION_LENGTH 256

typedef struct task {
    int pid;
    int start_time;
    int end_time;
    int priority;
    char description[MAX_DESCRIPTION_LENGTH];
} task_t;

typedef struct schedule {
    task_t tasks[MAX_TASKS];
    int next_task;
} schedule_t;

void init_schedule(schedule_t *schedule) {
    int i;
    for (i = 0; i < MAX_TASKS; i++) {
        schedule->tasks[i].pid = 0;
        schedule->tasks[i].start_time = 0;
        schedule->tasks[i].end_time = 0;
        schedule->tasks[i].priority = 0;
        strcpy(schedule->tasks[i].description, "");
    }
    schedule->next_task = 0;
}

void add_task(schedule_t *schedule, int priority, const char *description) {
    int i;
    for (i = 0; i < MAX_TASKS; i++) {
        if (schedule->tasks[i].pid == 0) {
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
    schedule->tasks[i].start_time = clock();
    schedule->next_task = i + 1;
}

void run_tasks(schedule_t *schedule) {
    int i;
    for (i = 0; i < schedule->next_task; i++) {
        if (schedule->tasks[i].pid == 0) {
            continue;
        }
        if (clock() - schedule->tasks[i].start_time > schedule->tasks[i].end_time) {
            kill(schedule->tasks[i].pid, SIGCONT);
            schedule->tasks[i].pid = 0;
        }
    }
}

int main() {
    schedule_t schedule;
    init_schedule(&schedule);

    add_task(&schedule, 1, "High priority task 1");
    add_task(&schedule, 2, "Medium priority task 2");
    add_task(&schedule, 3, "Low priority task 3");

    while (1) {
        run_tasks(&schedule);
        sleep(1);
    }

    return 0;
}