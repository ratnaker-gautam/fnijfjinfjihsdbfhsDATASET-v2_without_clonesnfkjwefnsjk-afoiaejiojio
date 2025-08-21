//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_TASKS 10

typedef struct {
    pthread_t thread_id;
    char task_name[20];
    int priority;
    int status;
} task_t;

task_t tasks[MAX_TASKS];
int num_tasks = 0;

void *task_runner(void *param) {
    task_t *task = (task_t *) param;
    printf("Running task %s with priority %d\n", task->task_name, task->priority);
    sleep(task->priority);
    printf("Finished task %s with priority %d\n", task->task_name, task->priority);
    task->status = 1;
    return NULL;
}

int add_task(char *name, int priority) {
    if (num_tasks == MAX_TASKS) {
        printf("Cannot add more than %d tasks\n", MAX_TASKS);
        return -1;
    }
    strcpy(tasks[num_tasks].task_name, name);
    tasks[num_tasks].priority = priority;
    tasks[num_tasks].status = 0;
    num_tasks++;
    return 0;
}

int run_tasks() {
    int i;
    for (i = 0; i < num_tasks; i++) {
        if (tasks[i].status == 0) {
            pthread_create(&tasks[i].thread_id, NULL, task_runner, &tasks[i]);
        }
    }
    for (i = 0; i < num_tasks; i++) {
        pthread_join(tasks[i].thread_id, NULL);
    }
    return 0;
}

int main() {
    add_task("Task 1", 3);
    add_task("Task 2", 1);
    add_task("Task 3", 5);
    run_tasks();
    return 0;
}