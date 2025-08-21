//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_TASKS 100

typedef struct {
    int id;
    int priority;
    int arrival_time;
    int burst_time;
    int remaining_burst_time;
    int waiting_time;
    int turnaround_time;
} Task;

void initialize_tasks(Task* tasks) {
    for (int i = 0; i < MAX_TASKS; i++) {
        tasks[i].id = i;
        tasks[i].priority = rand() % 10;
        tasks[i].arrival_time = rand() % 10;
        tasks[i].burst_time = rand() % 10;
        tasks[i].remaining_burst_time = tasks[i].burst_time;
        tasks[i].waiting_time = 0;
        tasks[i].turnaround_time = 0;
    }
}

void print_tasks(Task* tasks) {
    for (int i = 0; i < MAX_TASKS; i++) {
        printf("Task %d: ", tasks[i].id);
        printf("Priority: %d\n", tasks[i].priority);
        printf("Arrival Time: %d\n", tasks[i].arrival_time);
        printf("Burst Time: %d\n", tasks[i].burst_time);
        printf("Remaining Burst Time: %d\n", tasks[i].remaining_burst_time);
        printf("Waiting Time: %d\n", tasks[i].waiting_time);
        printf("Turnaround Time: %d\n", tasks[i].turnaround_time);
        printf("\n");
    }
}

void round_robin_scheduling(Task* tasks) {
    int current_time = 0;
    int completed_tasks = 0;
    int quantum = 2;

    while (completed_tasks < MAX_TASKS) {
        int i = 0;
        for (i = 0; i < MAX_TASKS; i++) {
            if (tasks[i].arrival_time <= current_time && tasks[i].remaining_burst_time > 0) {
                if (tasks[i].remaining_burst_time <= quantum) {
                    tasks[i].remaining_burst_time = 0;
                    tasks[i].turnaround_time = current_time - tasks[i].arrival_time - tasks[i].waiting_time;
                    completed_tasks++;
                } else {
                    tasks[i].remaining_burst_time -= quantum;
                    tasks[i].waiting_time += quantum;
                }
            }
        }
        current_time++;
    }
}

int main() {
    Task tasks[MAX_TASKS];
    initialize_tasks(tasks);
    print_tasks(tasks);
    round_robin_scheduling(tasks);
    print_tasks(tasks);
    return 0;
}