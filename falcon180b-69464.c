//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_TASKS 10
#define STACK_SIZE 1024

typedef struct {
    void (*function)(void *);
    void *argument;
    int period;
    time_t start_time;
    int task_id;
} Task;

Task tasks[MAX_TASKS];
int num_tasks = 0;

void *task_thread(void *arg) {
    Task *task = (Task *) arg;
    while (1) {
        time_t current_time = time(NULL);
        if (current_time >= task->start_time) {
            task->function(task->argument);
            task->start_time = current_time + task->period;
        }
        usleep(100000); // sleep for 100ms
    }
    return NULL;
}

int add_task(void (*function)(void *), void *argument, int period) {
    if (num_tasks >= MAX_TASKS) {
        printf("Maximum number of tasks reached.\n");
        return -1;
    }
    tasks[num_tasks].function = function;
    tasks[num_tasks].argument = argument;
    tasks[num_tasks].period = period;
    tasks[num_tasks].task_id = num_tasks;
    num_tasks++;
    return num_tasks - 1;
}

int main() {
    srand(time(NULL));
    int i;
    for (i = 0; i < 5; i++) {
        add_task(task_thread, NULL, rand() % 5);
    }
    for (i = 0; i < num_tasks; i++) {
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, task_thread, &tasks[i]);
    }
    while (1) {
        usleep(1000000); // sleep for 1s
    }
    return 0;
}