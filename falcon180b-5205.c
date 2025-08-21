//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_TASKS 10
#define STACK_SIZE 1024

typedef struct task_t {
    void (*func)(void *param);
    void *param;
    int priority;
    int status;
    pthread_t thread_id;
} task_t;

task_t tasks[MAX_TASKS];
int task_count = 0;

void task_scheduler() {
    while (1) {
        int highest_priority = -1;
        for (int i = 0; i < task_count; i++) {
            if (tasks[i].status == 0 && tasks[i].priority > highest_priority) {
                highest_priority = tasks[i].priority;
            }
        }

        if (highest_priority == -1) {
            continue;
        }

        for (int i = 0; i < task_count; i++) {
            if (tasks[i].status == 0 && tasks[i].priority == highest_priority) {
                tasks[i].status = 1;
                pthread_create(&tasks[i].thread_id, NULL, tasks[i].func, tasks[i].param);
                break;
            }
        }
    }
}

int add_task(void (*func)(void *param), void *param, int priority) {
    if (task_count >= MAX_TASKS) {
        return -1;
    }

    tasks[task_count].func = func;
    tasks[task_count].param = param;
    tasks[task_count].priority = priority;
    tasks[task_count].status = 0;
    task_count++;

    return 0;
}

void *thread_func(void *param) {
    task_t *task = (task_t *) param;

    task->func(task->param);

    task->status = 0;
    return NULL;
}

int main() {
    pthread_t thread_id;

    add_task(thread_func, NULL, 1);
    add_task(thread_func, NULL, 2);
    add_task(thread_func, NULL, 3);

    pthread_create(&thread_id, NULL, task_scheduler, NULL);

    return 0;
}