//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX_TASKS 10

typedef struct {
    int id;
    int priority;
    int execution_time;
    int waiting_time;
    int turnaround_time;
} Task;

Task tasks[MAX_TASKS];
int task_count = 0;

void add_task(int id, int priority, int execution_time) {
    if (task_count >= MAX_TASKS) {
        printf("Error: Task limit reached.\n");
        exit(1);
    }

    tasks[task_count].id = id;
    tasks[task_count].priority = priority;
    tasks[task_count].execution_time = execution_time;
    tasks[task_count].waiting_time = 0;
    tasks[task_count].turnaround_time = 0;

    task_count++;
}

void schedule_tasks() {
    int i, j, k, min_index;
    int current_time = 0;

    while (current_time < 100) {
        min_index = -1;

        for (i = 0; i < task_count; i++) {
            if (tasks[i].waiting_time <= current_time && (min_index == -1 || tasks[i].priority > tasks[min_index].priority)) {
                min_index = i;
            }
        }

        if (min_index == -1) {
            current_time++;
        } else {
            tasks[min_index].waiting_time = 0;
            tasks[min_index].turnaround_time += current_time;

            for (j = 0; j < task_count; j++) {
                if (j!= min_index) {
                    tasks[j].waiting_time += tasks[min_index].execution_time;
                }
            }

            current_time += tasks[min_index].execution_time;
        }
    }
}

void print_tasks() {
    int i;

    for (i = 0; i < task_count; i++) {
        printf("Task %d: Priority %d, Execution Time %d, Waiting Time %d, Turnaround Time %d\n", tasks[i].id, tasks[i].priority, tasks[i].execution_time, tasks[i].waiting_time, tasks[i].turnaround_time);
    }
}

int main() {
    int i;

    for (i = 0; i < MAX_TASKS; i++) {
        add_task(i, i, 10);
    }

    schedule_tasks();
    print_tasks();

    return 0;
}