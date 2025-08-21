//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_TASKS 10

typedef struct {
    int id;
    void (*func)(void *);
    void *arg;
} task_t;

task_t tasks[MAX_TASKS];
int num_tasks = 0;

void *task_runner(void *param) {
    task_t *task = (task_t *) param;
    task->func(task->arg);
    return NULL;
}

void add_task(int id, void (*func)(void *), void *arg) {
    if (num_tasks >= MAX_TASKS) {
        printf("Error: Task limit reached.\n");
        return;
    }

    tasks[num_tasks].id = id;
    tasks[num_tasks].func = func;
    tasks[num_tasks].arg = arg;
    num_tasks++;
}

int main() {
    int i;

    for (i = 0; i < MAX_TASKS; i++) {
        add_task(i, (void *) task_runner, NULL);
    }

    for (i = 0; i < MAX_TASKS; i++) {
        printf("Task %d added\n", i);
    }

    for (i = 0; i < num_tasks; i++) {
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, (void *) tasks[i].func, tasks[i].arg);
        printf("Task %d started\n", tasks[i].id);
    }

    for (i = 0; i < num_tasks; i++) {
        pthread_join(tasks[i].func, NULL);
        printf("Task %d completed\n", tasks[i].id);
    }

    return 0;
}