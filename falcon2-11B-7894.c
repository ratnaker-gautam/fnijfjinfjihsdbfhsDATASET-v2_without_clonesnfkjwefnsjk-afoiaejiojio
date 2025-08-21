//Falcon2-11B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_PROCESSES 5
#define MAX_TASKS 10

struct process {
    int pid;
    int arrival_time;
    int burst_time;
    int remaining_burst_time;
    int task_id;
    int completed_tasks;
};

int main() {
    // Create processes
    struct process processes[MAX_PROCESSES] = {
        {1, 0, 10, 10, 0, 0},
        {2, 3, 5, 5, 0, 0},
        {3, 4, 8, 8, 0, 0},
        {4, 7, 15, 15, 0, 0},
        {5, 9, 20, 20, 0, 0}
    };

    // Create tasks
    int tasks[MAX_TASKS] = {
        1, 2, 3, 4, 5, 6, 7, 8, 9, 10
    };

    struct process current_process;

    // Start the processes
    for (int i = 0; i < MAX_PROCESSES; i++) {
        current_process = processes[i];
        while (current_process.remaining_burst_time > 0) {
            int task_id = current_process.task_id;
            if (task_id < MAX_TASKS) {
                current_process.remaining_burst_time -= tasks[task_id];
                tasks[task_id] = 0;
            } else {
                printf("Task %d not found\n", task_id);
                break;
            }
        }
        current_process.completed_tasks++;
    }

    // Print the results
    for (int i = 0; i < MAX_PROCESSES; i++) {
        printf("Process %d completed %d tasks\n", processes[i].pid, processes[i].completed_tasks);
    }

    return 0;
}