//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_TASKS 10
#define MAX_TASK_NAME 20
#define MAX_TASK_TIME 100
#define MAX_TASK_COUNT 100

typedef struct {
    char name[MAX_TASK_NAME];
    time_t time;
    int count;
} task_t;

task_t tasks[MAX_TASKS];
int task_count = 0;

void add_task(char* name, time_t time, int count) {
    if (task_count >= MAX_TASKS) {
        printf("Error: Task limit reached.\n");
        return;
    }

    strncpy(tasks[task_count].name, name, MAX_TASK_NAME);
    tasks[task_count].time = time;
    tasks[task_count].count = count;

    task_count++;
}

void execute_tasks(time_t current_time) {
    for (int i = 0; i < task_count; i++) {
        if (tasks[i].time <= current_time) {
            printf("Executing task: %s\n", tasks[i].name);
            tasks[i].time += tasks[i].count;
        }
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_TASKS; i++) {
        char name[MAX_TASK_NAME];
        sprintf(name, "Task %d", i + 1);
        add_task(name, rand() % MAX_TASK_TIME, rand() % MAX_TASK_COUNT);
    }

    while (true) {
        time_t current_time = time(NULL);
        execute_tasks(current_time);
        sleep(1);
    }

    return 0;
}