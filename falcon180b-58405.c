//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TASKS 100

typedef struct {
    int id;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turnaround_time;
    int completion_time;
} Task;

Task tasks[MAX_TASKS];
int num_tasks = 0;

int compare_arrival_time(const void *a, const void *b) {
    return (*(Task*)a).arrival_time - (*(Task*)b).arrival_time;
}

void add_task(int id, int arrival_time, int burst_time) {
    tasks[num_tasks].id = id;
    tasks[num_tasks].arrival_time = arrival_time;
    tasks[num_tasks].burst_time = burst_time;
    tasks[num_tasks].waiting_time = 0;
    tasks[num_tasks].turnaround_time = 0;
    tasks[num_tasks].completion_time = 0;
    num_tasks++;
}

void execute_task(int task_id) {
    int i;
    for (i = 0; i < num_tasks; i++) {
        if (tasks[i].id == task_id) {
            tasks[i].completion_time = tasks[i].arrival_time + tasks[i].burst_time;
            break;
        }
    }
}

void schedule_tasks() {
    qsort(tasks, num_tasks, sizeof(Task), compare_arrival_time);

    int current_time = 0;
    int completed_tasks = 0;

    while (completed_tasks < num_tasks) {
        int i;
        for (i = 0; i < num_tasks; i++) {
            if (tasks[i].arrival_time <= current_time && tasks[i].completion_time > current_time) {
                execute_task(tasks[i].id);
                current_time = tasks[i].completion_time;
                completed_tasks++;
            }
        }
    }
}

int main() {
    int i;
    for (i = 0; i < MAX_TASKS; i++) {
        add_task(i, i*10, (i+1)*10);
    }

    schedule_tasks();

    for (i = 0; i < num_tasks; i++) {
        printf("Task %d: Arrival time %d, Burst time %d, Waiting time %d, Turnaround time %d, Completion time %d\n", tasks[i].id, tasks[i].arrival_time, tasks[i].burst_time, tasks[i].waiting_time, tasks[i].turnaround_time, tasks[i].completion_time);
    }

    return 0;
}