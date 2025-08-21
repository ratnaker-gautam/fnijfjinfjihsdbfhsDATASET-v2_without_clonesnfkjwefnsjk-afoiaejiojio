//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_TASKS 100
#define MAX_PRIORITY 10
#define MAX_WAIT_TIME 10

typedef struct task {
    int id;
    int priority;
    int wait_time;
    int start_time;
    int end_time;
    bool is_completed;
} task_t;

task_t tasks[MAX_TASKS];
int task_count = 0;
int current_time = 0;

void add_task(int id, int priority, int wait_time) {
    if (task_count >= MAX_TASKS) {
        printf("Error: Task limit reached.\n");
        return;
    }

    tasks[task_count].id = id;
    tasks[task_count].priority = priority;
    tasks[task_count].wait_time = wait_time;
    tasks[task_count].start_time = current_time + wait_time;
    tasks[task_count].end_time = tasks[task_count].start_time + 1;
    tasks[task_count].is_completed = false;

    task_count++;
}

void schedule_tasks() {
    for (int i = 0; i < task_count; i++) {
        if (!tasks[i].is_completed && tasks[i].start_time <= current_time) {
            printf("Starting task %d at time %d.\n", tasks[i].id, current_time);
            tasks[i].is_completed = true;
        }
    }
}

void print_tasks() {
    for (int i = 0; i < task_count; i++) {
        printf("Task %d: Priority %d, Wait time %d, Start time %d, End time %d, Status %s\n", tasks[i].id, tasks[i].priority, tasks[i].wait_time, tasks[i].start_time, tasks[i].end_time, tasks[i].is_completed? "Completed" : "Pending");
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_TASKS; i++) {
        int id = rand() % MAX_TASKS;
        int priority = rand() % MAX_PRIORITY;
        int wait_time = rand() % MAX_WAIT_TIME;

        add_task(id, priority, wait_time);
    }

    for (int i = 0; i < MAX_TASKS; i++) {
        print_tasks();
        schedule_tasks();
        current_time++;
    }

    return 0;
}