//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_TASKS 100
#define MAX_PRIORITY 10

typedef struct {
    char name[20];
    int priority;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Task;

void add_task(Task *task_list, int task_count, char name[], int priority, int burst_time) {
    if (task_count >= MAX_TASKS) {
        printf("Error: Task list is full.\n");
        return;
    }

    task_list[task_count].name[0] = '\0';
    strcpy(task_list[task_count].name, name);
    task_list[task_count].priority = priority;
    task_list[task_count].burst_time = burst_time;
    task_count++;
}

void execute_tasks(Task *task_list, int task_count) {
    int completed_tasks = 0;
    int current_time = 0;
    int current_task = 0;

    while (completed_tasks < task_count) {
        if (current_task >= task_count) {
            current_task = 0;
            current_time += 1;
        }

        if (task_list[current_task].burst_time > current_time) {
            task_list[current_task].burst_time -= current_time;
            current_time += task_list[current_task].burst_time;
        } else {
            task_list[current_task].burst_time -= current_time;
            current_time += task_list[current_task].burst_time;
            completed_tasks++;
        }

        current_task++;
    }
}

void print_tasks(Task *task_list, int task_count) {
    for (int i = 0; i < task_count; i++) {
        printf("Task %d: %s, Priority: %d, Burst Time: %d\n", i+1, task_list[i].name, task_list[i].priority, task_list[i].burst_time);
    }
}

int main() {
    Task task_list[MAX_TASKS];
    int task_count = 0;

    add_task(task_list, task_count, "Task A", 1, 5);
    add_task(task_list, task_count, "Task B", 2, 3);
    add_task(task_list, task_count, "Task C", 3, 8);
    add_task(task_list, task_count, "Task D", 4, 2);
    add_task(task_list, task_count, "Task E", 5, 6);

    printf("Task List:\n");
    print_tasks(task_list, task_count);

    execute_tasks(task_list, task_count);

    printf("\nCompleted Task List:\n");
    print_tasks(task_list, task_count);

    return 0;
}