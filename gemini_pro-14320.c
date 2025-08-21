//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TASKS 10

typedef struct task {
    char *name;
    int priority;
    int arrival_time;
    int execution_time;
    int start_time;
    int finish_time;
    int turnaround_time;
    int waiting_time;
    int response_time;
} task;

void print_task(task *task) {
    printf("%s %d %d %d %d %d %d %d %d\n", task->name, task->priority, task->arrival_time, task->execution_time, task->start_time, task->finish_time, task->turnaround_time, task->waiting_time, task->response_time);
}

void print_tasks(task *tasks, int num_tasks) {
    for (int i = 0; i < num_tasks; i++) {
        print_task(&tasks[i]);
    }
}

void schedule_tasks(task *tasks, int num_tasks, int scheduling_algorithm) {
    // Sort the tasks by arrival time
    for (int i = 0; i < num_tasks - 1; i++) {
        for (int j = i + 1; j < num_tasks; j++) {
            if (tasks[i].arrival_time > tasks[j].arrival_time) {
                task temp = tasks[i];
                tasks[i] = tasks[j];
                tasks[j] = temp;
            }
        }
    }

    // Initialize the scheduling parameters
    int current_time = 0;
    int num_completed_tasks = 0;
    int total_turnaround_time = 0;
    int total_waiting_time = 0;
    int total_response_time = 0;

    // Schedule the tasks according to the chosen scheduling algorithm
    while (num_completed_tasks < num_tasks) {
        // Find the highest priority task that has arrived and is not yet completed
        int highest_priority_task_index = -1;
        for (int i = 0; i < num_tasks; i++) {
            if (tasks[i].arrival_time <= current_time && tasks[i].finish_time == -1) {
                if (highest_priority_task_index == -1 || tasks[i].priority > tasks[highest_priority_task_index].priority) {
                    highest_priority_task_index = i;
                }
            }
        }

        // If there are no tasks that can be scheduled, increment the current time and try again
        if (highest_priority_task_index == -1) {
            current_time++;
            continue;
        }

        // Schedule the highest priority task
        task *highest_priority_task = &tasks[highest_priority_task_index];
        highest_priority_task->start_time = current_time;
        highest_priority_task->finish_time = current_time + highest_priority_task->execution_time;
        highest_priority_task->turnaround_time = highest_priority_task->finish_time - highest_priority_task->arrival_time;
        highest_priority_task->waiting_time = highest_priority_task->start_time - highest_priority_task->arrival_time;
        highest_priority_task->response_time = highest_priority_task->start_time - highest_priority_task->arrival_time;

        // Update the scheduling parameters
        current_time = highest_priority_task->finish_time;
        num_completed_tasks++;
        total_turnaround_time += highest_priority_task->turnaround_time;
        total_waiting_time += highest_priority_task->waiting_time;
        total_response_time += highest_priority_task->response_time;
    }

    // Print the scheduling statistics
    printf("Scheduling Algorithm: %d\n", scheduling_algorithm);
    printf("Average Turnaround Time: %.2f\n", (float)total_turnaround_time / num_tasks);
    printf("Average Waiting Time: %.2f\n", (float)total_waiting_time / num_tasks);
    printf("Average Response Time: %.2f\n", (float)total_response_time / num_tasks);
}

int main() {
    // Create a set of tasks
    task tasks[] = {
        {"Task 1", 1, 0, 5},
        {"Task 2", 2, 2, 3},
        {"Task 3", 3, 4, 4},
        {"Task 4", 4, 6, 2},
        {"Task 5", 5, 8, 1}
    };

    int num_tasks = sizeof(tasks) / sizeof(task);

    // Schedule the tasks using the FCFS algorithm
    schedule_tasks(tasks, num_tasks, 1);

    // Schedule the tasks using the SJF algorithm
    schedule_tasks(tasks, num_tasks, 2);

    // Schedule the tasks using the RR algorithm
    schedule_tasks(tasks, num_tasks, 3);

    return 0;
}