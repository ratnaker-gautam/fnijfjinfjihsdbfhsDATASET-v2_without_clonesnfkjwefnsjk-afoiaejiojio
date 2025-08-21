//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <time.h>

#define MAX_TASKS 100
#define MAX_TASK_NAME_LEN 32
#define MAX_TASK_DESC_LEN 1024

typedef struct task {
    char name[MAX_TASK_NAME_LEN];
    char desc[MAX_TASK_DESC_LEN];
    time_t start_time;
    time_t end_time;
    int status;
} task_t;

typedef struct task_scheduler {
    task_t tasks[MAX_TASKS];
    int num_tasks;
} task_scheduler_t;

task_scheduler_t scheduler;

void init_scheduler() {
    scheduler.num_tasks = 0;
}

int add_task(char *name, char *desc, time_t start_time, time_t end_time) {
    if (scheduler.num_tasks >= MAX_TASKS) {
        return -1;
    }

    strcpy(scheduler.tasks[scheduler.num_tasks].name, name);
    strcpy(scheduler.tasks[scheduler.num_tasks].desc, desc);
    scheduler.tasks[scheduler.num_tasks].start_time = start_time;
    scheduler.tasks[scheduler.num_tasks].end_time = end_time;
    scheduler.tasks[scheduler.num_tasks].status = 0;

    scheduler.num_tasks++;

    return 0;
}

void print_scheduler() {
    printf("Tasks:\n");
    for (int i = 0; i < scheduler.num_tasks; i++) {
        printf("  %s (%s): %s - %s\n", scheduler.tasks[i].name, scheduler.tasks[i].desc, ctime(&scheduler.tasks[i].start_time), ctime(&scheduler.tasks[i].end_time));
    }
}

int run_scheduler() {
    while (1) {
        time_t now = time(NULL);

        for (int i = 0; i < scheduler.num_tasks; i++) {
            if (scheduler.tasks[i].start_time <= now && scheduler.tasks[i].end_time >= now) {
                if (scheduler.tasks[i].status == 0) {
                    printf("Starting task: %s (%s)\n", scheduler.tasks[i].name, scheduler.tasks[i].desc);
                    scheduler.tasks[i].status = 1;
                }
            } else if (scheduler.tasks[i].status == 1) {
                printf("Stopping task: %s (%s)\n", scheduler.tasks[i].name, scheduler.tasks[i].desc);
                scheduler.tasks[i].status = 0;
            }
        }

        sleep(1);
    }

    return 0;
}

int main() {
    init_scheduler();

    add_task("Task 1", "This is task 1", time(NULL) + 10, time(NULL) + 20);
    add_task("Task 2", "This is task 2", time(NULL) + 20, time(NULL) + 30);
    add_task("Task 3", "This is task 3", time(NULL) + 30, time(NULL) + 40);

    print_scheduler();

    run_scheduler();

    return 0;
}