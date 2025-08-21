//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_TASKS 100
#define MAX_PRIORITY 10

typedef struct {
    int id;
    int priority;
    int duration;
    int start_time;
    int end_time;
    int status;
} Task;

Task tasks[MAX_TASKS];
int task_count = 0;

void add_task(int id, int priority, int duration) {
    if (task_count >= MAX_TASKS) {
        printf("Error: maximum task limit reached\n");
        return;
    }

    tasks[task_count].id = id;
    tasks[task_count].priority = priority;
    tasks[task_count].duration = duration;
    tasks[task_count].start_time = 0;
    tasks[task_count].end_time = 0;
    tasks[task_count].status = 0;

    task_count++;
}

void schedule_tasks() {
    int i, j, k;
    int current_time = 0;

    while (current_time < MAX_TASKS) {
        for (i = 0; i < task_count; i++) {
            if (tasks[i].status == 0 && tasks[i].start_time == current_time) {
                tasks[i].status = 1;

                for (j = i + 1; j < task_count; j++) {
                    if (tasks[j].status == 0 && tasks[j].priority > tasks[i].priority) {
                        tasks[j].start_time += tasks[i].duration;
                    } else if (tasks[j].status == 0 && tasks[j].priority == tasks[i].priority) {
                        tasks[j].start_time = current_time + tasks[i].duration;
                    }
                }

                current_time += tasks[i].duration;
            } else if (tasks[i].status == 1) {
                tasks[i].status = 2;

                for (j = i + 1; j < task_count; j++) {
                    if (tasks[j].status == 0 && tasks[j].priority > tasks[i].priority) {
                        tasks[j].start_time -= tasks[i].duration;
                    } else if (tasks[j].status == 0 && tasks[j].priority == tasks[i].priority) {
                        tasks[j].start_time = current_time - tasks[i].duration;
                    }
                }

                current_time -= tasks[i].duration;
            }
        }

        current_time++;
    }
}

void execute_tasks() {
    int i;

    for (i = 0; i < task_count; i++) {
        if (tasks[i].status == 1) {
            printf("Task %d started at %d and ended at %d\n", tasks[i].id, tasks[i].start_time, tasks[i].end_time);
        }
    }
}

int main() {
    int i;

    for (i = 0; i < MAX_TASKS; i++) {
        add_task(i, i % MAX_PRIORITY, i);
    }

    schedule_tasks();
    execute_tasks();

    return 0;
}