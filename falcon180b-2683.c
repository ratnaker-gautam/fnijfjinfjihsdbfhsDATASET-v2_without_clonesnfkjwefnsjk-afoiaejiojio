//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TASKS 100
#define MAX_TASK_NAME_LENGTH 100

typedef struct {
    char name[MAX_TASK_NAME_LENGTH];
    int period;
    int deadline;
    int burst_time;
    int remaining_time;
} task_t;

void init_task(task_t* task, char* name, int period, int deadline, int burst_time) {
    strcpy(task->name, name);
    task->period = period;
    task->deadline = deadline;
    task->burst_time = burst_time;
    task->remaining_time = burst_time;
}

int compare_tasks(const void* a, const void* b) {
    task_t* task_a = (task_t*)a;
    task_t* task_b = (task_t*)b;

    if(task_a->deadline < task_b->deadline) {
        return -1;
    } else if(task_a->deadline > task_b->deadline) {
        return 1;
    } else {
        return 0;
    }
}

void execute_task(task_t* task) {
    printf("Executing task: %s\n", task->name);
    task->remaining_time -= task->burst_time;
}

void schedule_tasks(task_t* tasks, int num_tasks) {
    qsort(tasks, num_tasks, sizeof(task_t), compare_tasks);

    int current_time = 0;
    while(current_time <= 1000) {
        for(int i = 0; i < num_tasks; i++) {
            task_t* task = &tasks[i];

            if(current_time >= task->deadline) {
                printf("Task %s missed deadline at time %d\n", task->name, current_time);
            } else if(current_time >= task->remaining_time) {
                execute_task(task);
                task->remaining_time = task->period;
            }
        }

        current_time++;
    }
}

int main() {
    task_t tasks[MAX_TASKS];

    init_task(&tasks[0], "Task A", 2, 5, 3);
    init_task(&tasks[1], "Task B", 3, 10, 5);
    init_task(&tasks[2], "Task C", 5, 15, 8);
    init_task(&tasks[3], "Task D", 1, 20, 2);

    int num_tasks = 4;

    schedule_tasks(tasks, num_tasks);

    return 0;
}