//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_TASKS 10

typedef struct {
    int id;
    int priority;
    int burst_time;
    int waiting_time;
    int turnaround_time;
    int completion_time;
} Task;

Task tasks[MAX_TASKS];
int num_tasks = 0;

void add_task(int id, int priority, int burst_time) {
    if (num_tasks >= MAX_TASKS) {
        printf("Error: Maximum number of tasks reached.\n");
        return;
    }

    tasks[num_tasks].id = id;
    tasks[num_tasks].priority = priority;
    tasks[num_tasks].burst_time = burst_time;
    num_tasks++;
}

void execute_tasks() {
    int current_time = 0;
    int completed_tasks = 0;

    while (completed_tasks < num_tasks) {
        int min_burst_time = 9999;
        int min_index = -1;

        for (int i = 0; i < num_tasks; i++) {
            if (tasks[i].burst_time <= min_burst_time && tasks[i].waiting_time == 0) {
                min_burst_time = tasks[i].burst_time;
                min_index = i;
            }
        }

        if (min_index == -1) {
            current_time++;
        } else {
            tasks[min_index].waiting_time = current_time - tasks[min_index].burst_time;
            tasks[min_index].turnaround_time = current_time - tasks[min_index].waiting_time + tasks[min_index].burst_time;
            tasks[min_index].completion_time = current_time - tasks[min_index].waiting_time + tasks[min_index].burst_time;
            completed_tasks++;
        }
    }
}

void* task_scheduler(void* arg) {
    execute_tasks();
    pthread_exit(0);
}

int main() {
    pthread_t thread;

    add_task(1, 3, 5);
    add_task(2, 1, 3);
    add_task(3, 2, 4);

    pthread_create(&thread, NULL, task_scheduler, NULL);
    pthread_join(thread, NULL);

    for (int i = 0; i < num_tasks; i++) {
        printf("Task %d: Priority = %d, Burst Time = %d, Waiting Time = %d, Turnaround Time = %d, Completion Time = %d\n",
               tasks[i].id, tasks[i].priority, tasks[i].burst_time, tasks[i].waiting_time, tasks[i].turnaround_time, tasks[i].completion_time);
    }

    return 0;
}