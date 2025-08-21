//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_TASKS 100
#define MAX_TASK_NAME_LENGTH 20
#define MAX_TASK_COMMAND_LENGTH 100

typedef struct {
    char name[MAX_TASK_NAME_LENGTH];
    char command[MAX_TASK_COMMAND_LENGTH];
    int frequency; // in seconds
} Task;

int num_tasks = 0;
Task tasks[MAX_TASKS];

void *run_task(void *arg) {
    Task *task = arg;
    while (1) {
        sleep(task->frequency);
        system(task->command);
    }
    return NULL;
}

void add_task(char *name, char *command, int frequency) {
    if (num_tasks >= MAX_TASKS) {
        printf("Maximum number of tasks reached.\n");
        return;
    }
    strncpy(tasks[num_tasks].name, name, MAX_TASK_NAME_LENGTH);
    strncpy(tasks[num_tasks].command, command, MAX_TASK_COMMAND_LENGTH);
    tasks[num_tasks].frequency = frequency;
    num_tasks++;
}

int main() {
    pthread_t threads[MAX_TASKS];
    int i;

    for (i = 0; i < num_tasks; i++) {
        printf("Starting task %s...\n", tasks[i].name);
        pthread_create(&threads[i], NULL, run_task, &tasks[i]);
    }

    while (1) {
        sleep(1);
    }

    return 0;
}