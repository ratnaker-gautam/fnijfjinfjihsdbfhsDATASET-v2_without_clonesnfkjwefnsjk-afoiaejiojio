//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TASKS 100
#define MAX_TASK_NAME_LENGTH 50

typedef struct {
    char name[MAX_TASK_NAME_LENGTH];
    int interval;
    time_t next_run;
} Task;

int task_count = 0;
Task tasks[MAX_TASKS];

void add_task(char* name, int interval) {
    if (task_count >= MAX_TASKS) {
        printf("Error: Task limit reached.\n");
        return;
    }

    strncpy(tasks[task_count].name, name, MAX_TASK_NAME_LENGTH);
    tasks[task_count].interval = interval;
    tasks[task_count].next_run = time(NULL) + interval;
    task_count++;
}

void run_tasks() {
    time_t current_time = time(NULL);

    for (int i = 0; i < task_count; i++) {
        if (current_time >= tasks[i].next_run) {
            printf("Running task '%s'...\n", tasks[i].name);
            system(tasks[i].name);
            tasks[i].next_run = current_time + tasks[i].interval;
        }
    }
}

int main() {
    add_task("Task 1", 5);
    add_task("Task 2", 10);
    add_task("Task 3", 15);

    while (1) {
        sleep(1);
        run_tasks();
    }

    return 0;
}