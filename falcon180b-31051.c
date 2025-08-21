//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_TASKS 10

struct task {
    int id;
    int priority;
    void (*func)(void *);
    void *data;
};

void *task_runner(void *param) {
    struct task *task = (struct task *) param;
    task->func(task->data);
    return NULL;
}

int add_task(struct task *task_list, int num_tasks, int id, int priority, void (*func)(void *), void *data) {
    if (num_tasks >= MAX_TASKS) {
        return -1;
    }
    task_list[num_tasks].id = id;
    task_list[num_tasks].priority = priority;
    task_list[num_tasks].func = func;
    task_list[num_tasks].data = data;
    num_tasks++;
    return 0;
}

int main(int argc, char **argv) {
    pthread_t threads[MAX_TASKS];
    struct task task_list[MAX_TASKS];
    int num_tasks = 0;

    // Add tasks
    add_task(task_list, num_tasks, 1, 1, &task_runner, NULL);
    add_task(task_list, num_tasks, 2, 2, &task_runner, NULL);
    add_task(task_list, num_tasks, 3, 3, &task_runner, NULL);

    // Start threads
    for (int i = 0; i < num_tasks; i++) {
        pthread_create(&threads[i], NULL, &task_runner, (void *)&task_list[i]);
    }

    // Join threads
    for (int i = 0; i < num_tasks; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}