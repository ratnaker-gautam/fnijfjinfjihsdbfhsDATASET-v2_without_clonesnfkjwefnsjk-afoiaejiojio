//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TASKS 100
#define MAX_PRIORITY 10

struct task {
    int id;
    int priority;
    int period;
    int deadline;
    int burst;
    int remaining_time;
};

void add_task(struct task *tasks, int *num_tasks, int id, int priority, int period, int deadline, int burst) {
    if (*num_tasks >= MAX_TASKS) {
        printf("Error: Too many tasks!\n");
        exit(1);
    }

    tasks[*num_tasks].id = id;
    tasks[*num_tasks].priority = priority;
    tasks[*num_tasks].period = period;
    tasks[*num_tasks].deadline = deadline;
    tasks[*num_tasks].burst = burst;
    tasks[*num_tasks].remaining_time = period;

    (*num_tasks)++;
}

int execute_tasks(struct task *tasks, int num_tasks, int quantum) {
    int current_time = 0;
    int current_task = 0;

    while (current_time < num_tasks * tasks[0].period) {
        if (tasks[current_task].remaining_time > 0) {
            if (tasks[current_task].remaining_time > quantum) {
                tasks[current_task].remaining_time -= quantum;
                current_time += quantum;
            } else {
                tasks[current_task].remaining_time = 0;
                current_time += tasks[current_task].remaining_time;
            }
        } else {
            current_task = (current_task + 1) % num_tasks;
        }
    }

    return current_time;
}

int main() {
    struct task tasks[MAX_TASKS];
    int num_tasks = 0;

    add_task(tasks, &num_tasks, 1, 3, 20, 30, 10);
    add_task(tasks, &num_tasks, 2, 2, 10, 20, 5);
    add_task(tasks, &num_tasks, 3, 1, 5, 15, 3);

    int quantum = 5;
    int total_time = execute_tasks(tasks, num_tasks, quantum);

    printf("Total time: %d\n", total_time);

    return 0;
}