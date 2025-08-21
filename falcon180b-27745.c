//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX_TASKS 10
#define STACK_SIZE 1024

struct task {
    void (*func)(void *arg);
    void *arg;
    struct task *next;
};

typedef struct task Task;

Task *task_list = NULL;
pthread_t threads[MAX_TASKS];

void *task_runner(void *arg) {
    Task *task = (Task *) arg;
    task->func(task->arg);
    free(task);
    return NULL;
}

int task_add(void (*func)(void *arg), void *arg) {
    Task *task = malloc(sizeof(Task));
    if (task == NULL) {
        printf("Error: Out of memory\n");
        return -1;
    }
    task->func = func;
    task->arg = arg;
    task->next = NULL;
    if (task_list == NULL) {
        task_list = task;
    } else {
        Task *last = task_list;
        while (last->next!= NULL) {
            last = last->next;
        }
        last->next = task;
    }
    return 0;
}

int task_remove(void (*func)(void *arg)) {
    Task *task = task_list;
    Task *prev = NULL;
    while (task!= NULL && task->func!= func) {
        prev = task;
        task = task->next;
    }
    if (task == NULL) {
        return -1;
    }
    if (prev == NULL) {
        task_list = task->next;
    } else {
        prev->next = task->next;
    }
    free(task);
    return 0;
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < MAX_TASKS; i++) {
        int sleep_time = rand() % 10;
        task_add(task_runner, &sleep_time);
        printf("Added task %d with sleep time %d\n", i, sleep_time);
        sleep(1);
    }
    while (task_list!= NULL) {
        Task *task = task_list;
        task_list = task_list->next;
        free(task);
    }
    return 0;
}