//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TASKS 10
#define MAX_PRIORITY 10

typedef struct task {
    int id;
    int priority;
    time_t start_time;
    time_t end_time;
    int runtime;
    int period;
    int deadline;
    int burst;
    int waiting_time;
    int turnaround_time;
} Task;

void init_task(Task *task, int id, int priority, time_t start_time, time_t end_time, int runtime, int period) {
    task->id = id;
    task->priority = priority;
    task->start_time = start_time;
    task->end_time = end_time;
    task->runtime = runtime;
    task->period = period;
    task->deadline = start_time + period;
    task->burst = runtime;
    task->waiting_time = 0;
    task->turnaround_time = 0;
}

void print_task(Task *task) {
    printf("Task ID: %d, Priority: %d, Start time: %ld, End time: %ld, Runtime: %d, Period: %d, Deadline: %ld, Burst: %d, Waiting time: %d, Turnaround time: %d\n",
           task->id, task->priority, task->start_time, task->end_time, task->runtime, task->period, task->deadline, task->burst, task->waiting_time, task->turnaround_time);
}

int compare_tasks(const void *a, const void *b) {
    const Task *task1 = a;
    const Task *task2 = b;

    if (task1->deadline < task2->deadline) {
        return -1;
    } else if (task1->deadline > task2->deadline) {
        return 1;
    } else {
        return 0;
    }
}

void schedule_tasks(Task tasks[], int num_tasks) {
    qsort(tasks, num_tasks, sizeof(Task), compare_tasks);

    int current_time = 0;
    int completed_tasks = 0;

    while (completed_tasks < num_tasks) {
        for (int i = 0; i < num_tasks; i++) {
            if (tasks[i].start_time <= current_time && tasks[i].end_time > current_time) {
                tasks[i].waiting_time = current_time - tasks[i].start_time;
                tasks[i].turnaround_time = tasks[i].waiting_time + tasks[i].runtime;
                current_time += tasks[i].burst;
                completed_tasks++;
            }
        }
    }
}

int main() {
    Task tasks[MAX_TASKS];
    int num_tasks = 0;

    init_task(&tasks[num_tasks], 1, 5, 0, 10, 2, 2);
    num_tasks++;
    init_task(&tasks[num_tasks], 2, 3, 0, 15, 3, 3);
    num_tasks++;
    init_task(&tasks[num_tasks], 3, 2, 0, 20, 4, 4);
    num_tasks++;
    init_task(&tasks[num_tasks], 4, 1, 0, 25, 5, 5);
    num_tasks++;

    schedule_tasks(tasks, num_tasks);

    for (int i = 0; i < num_tasks; i++) {
        print_task(&tasks[i]);
    }

    return 0;
}