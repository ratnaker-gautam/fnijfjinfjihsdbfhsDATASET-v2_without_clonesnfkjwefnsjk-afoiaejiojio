//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX_TASKS 100

typedef struct task {
    int id;
    int priority;
    int period;
    int deadline;
    int burst_time;
    int remaining_time;
} task_t;

task_t tasks[MAX_TASKS];
int task_count = 0;
int current_time = 0;
int quantum = 10; // time slice in milliseconds

void add_task(int id, int priority, int period, int deadline, int burst_time) {
    if (task_count >= MAX_TASKS) {
        printf("Error: Task table is full.\n");
        return;
    }

    tasks[task_count].id = id;
    tasks[task_count].priority = priority;
    tasks[task_count].period = period;
    tasks[task_count].deadline = deadline;
    tasks[task_count].burst_time = burst_time;
    tasks[task_count].remaining_time = burst_time;

    task_count++;
}

void execute_tasks() {
    while (1) {
        usleep(quantum * 1000); // sleep for one time slice
        current_time++;

        int i;
        for (i = 0; i < task_count; i++) {
            if (tasks[i].remaining_time > 0) {
                tasks[i].remaining_time--;
            } else {
                printf("Task %d completed.\n", tasks[i].id);
            }
        }

        if (current_time == tasks[0].deadline) {
            printf("All tasks completed.\n");
            break;
        }
    }
}

int main() {
    add_task(1, 5, 5, 15, 5);
    add_task(2, 3, 5, 10, 5);
    add_task(3, 1, 5, 5, 5);

    execute_tasks();

    return 0;
}