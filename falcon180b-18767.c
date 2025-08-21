//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_TASKS 100

struct task {
    int id;
    int priority;
    int duration;
    int start_time;
    int end_time;
    int status;
};

struct task tasks[MAX_TASKS];
int num_tasks = 0;

void *run_task(void *arg) {
    int task_id = *(int *) arg;
    struct task *task = &tasks[task_id];
    int start_time = task->start_time;
    int end_time = task->end_time;
    int duration = task->duration;

    printf("Task %d started at time %d\n", task_id, start_time);
    sleep(duration);
    printf("Task %d ended at time %d\n", task_id, end_time);

    task->status = 1;
    return NULL;
}

void add_task(int id, int priority, int duration, int start_time, int end_time) {
    if (num_tasks >= MAX_TASKS) {
        printf("Maximum number of tasks reached\n");
        return;
    }

    tasks[num_tasks].id = id;
    tasks[num_tasks].priority = priority;
    tasks[num_tasks].duration = duration;
    tasks[num_tasks].start_time = start_time;
    tasks[num_tasks].end_time = end_time;
    tasks[num_tasks].status = 0;
    num_tasks++;
}

void schedule_tasks() {
    int i, j;
    int current_time = 0;

    while (current_time < 1000) {
        for (i = 0; i < num_tasks; i++) {
            if (tasks[i].status == 0 && tasks[i].start_time == current_time) {
                pthread_t thread_id;
                pthread_create(&thread_id, NULL, run_task, &i);
                tasks[i].status = 1;
            }
        }

        current_time++;
        sleep(1);
    }
}

int main() {
    add_task(1, 3, 50, 10, 60);
    add_task(2, 2, 100, 20, 120);
    add_task(3, 1, 75, 30, 105);

    schedule_tasks();

    return 0;
}