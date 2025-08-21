//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of tasks
#define MAX_TASKS 10

// Define the task structure
typedef struct {
    int priority;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Task;

// Define the task queue
Task task_queue[MAX_TASKS];

// Define the current time
int current_time = 0;

// Define the time quantum
int time_quantum = 2;

// Define the total number of tasks
int total_tasks = 0;

// Define the function to add a new task
void add_task(int priority, int arrival_time, int burst_time) {
    if (total_tasks >= MAX_TASKS) {
        printf("Error: Task queue is full.\n");
        return;
    }

    total_tasks++;

    int i = total_tasks - 1;

    task_queue[i].priority = priority;
    task_queue[i].arrival_time = arrival_time;
    task_queue[i].burst_time = burst_time;
    task_queue[i].waiting_time = 0;
    task_queue[i].turnaround_time = 0;
}

// Define the function to execute the next task
void execute_next_task() {
    if (total_tasks == 0) {
        printf("Error: Task queue is empty.\n");
        return;
    }

    if (current_time >= task_queue[0].arrival_time) {
        current_time += time_quantum;

        int i = 0;

        for (i = 0; i < total_tasks; i++) {
            if (task_queue[i].arrival_time == current_time && task_queue[i].burst_time > 0) {
                break;
            }
        }

        if (i == total_tasks) {
            printf("All tasks completed.\n");
            exit(0);
        }

        task_queue[i].burst_time -= time_quantum;

        if (task_queue[i].burst_time <= 0) {
            current_time += task_queue[i].burst_time;

            task_queue[i].waiting_time += current_time - task_queue[i].arrival_time - task_queue[i].burst_time;
            task_queue[i].turnaround_time += current_time - task_queue[i].arrival_time;

            total_tasks--;
        }
    } else {
        printf("No task arrived.\n");
    }
}

// Define the main function
int main() {
    add_task(3, 0, 3);
    add_task(2, 1, 2);
    add_task(1, 2, 3);
    add_task(0, 3, 2);

    execute_next_task();

    return 0;
}