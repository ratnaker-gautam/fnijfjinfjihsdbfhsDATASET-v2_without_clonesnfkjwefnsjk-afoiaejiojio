//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX_TASKS 10
#define STACK_SIZE 1024

typedef struct task {
    void (*function)(void *arg);
    void *arg;
    struct task *next;
} task_t;

task_t *task_list = NULL;

void add_task(void (*function)(void *arg), void *arg) {
    task_t *new_task = malloc(sizeof(task_t));
    if (new_task == NULL) {
        printf("Error: Unable to allocate memory for new task.\n");
        exit(1);
    }

    new_task->function = function;
    new_task->arg = arg;
    new_task->next = NULL;

    if (task_list == NULL) {
        task_list = new_task;
    } else {
        task_t *current_task = task_list;
        while (current_task->next!= NULL) {
            current_task = current_task->next;
        }
        current_task->next = new_task;
    }
}

void *task_thread(void *arg) {
    task_t *current_task = arg;
    while (current_task!= NULL) {
        current_task->function(current_task->arg);
        current_task = current_task->next;
    }
    return NULL;
}

int main() {
    pthread_t threads[MAX_TASKS];
    int i;

    for (i = 0; i < MAX_TASKS; i++) {
        pthread_create(&threads[i], NULL, task_thread, NULL);
    }

    while (1) {
        add_task(printf, "Hello, World!\n");
        sleep(1);
    }

    return 0;
}