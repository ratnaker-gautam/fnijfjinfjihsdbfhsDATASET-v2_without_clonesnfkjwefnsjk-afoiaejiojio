//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_TASKS 10
#define STACK_SIZE 1024

struct task {
    void (*function)(void *);
    void *argument;
    struct timespec start_time;
    int period; // in seconds
};

void *task_runner(void *arg) {
    struct task *task = (struct task *) arg;

    while (1) {
        clock_nanosleep(CLOCK_MONOTONIC, 0, &(task->start_time), NULL);

        task->function(task->argument);

        clock_nanosleep(CLOCK_MONOTONIC, 0, &(task->start_time), NULL);
    }

    return NULL;
}

int add_task(struct task *tasks, int num_tasks, void (*function)(void *), void *argument, int period) {
    if (num_tasks >= MAX_TASKS) {
        printf("Error: Maximum number of tasks reached.\n");
        return -1;
    }

    tasks[num_tasks].function = function;
    tasks[num_tasks].argument = argument;
    tasks[num_tasks].start_time.tv_sec = 0;
    tasks[num_tasks].start_time.tv_nsec = 0;
    tasks[num_tasks].period = period;

    num_tasks++;

    return 0;
}

int main() {
    pthread_t threads[MAX_TASKS];
    struct task tasks[MAX_TASKS];
    int num_tasks = 0;

    add_task(tasks, num_tasks, task_runner, NULL, 1);

    for (int i = 0; i < num_tasks; i++) {
        pthread_create(&threads[i], NULL, task_runner, &tasks[i]);
    }

    for (int i = 0; i < num_tasks; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}