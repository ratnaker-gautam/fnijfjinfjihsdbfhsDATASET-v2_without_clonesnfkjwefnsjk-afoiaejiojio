//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TASKS 100
#define MAX_PRIORITY 10

typedef struct task {
    char name[20];
    int priority;
    int duration;
    int start_time;
    int end_time;
} Task;

void add_task(Task *tasks, int num_tasks, char name[], int priority, int duration) {
    int i;
    for (i = 0; i < num_tasks; i++) {
        if (strcmp(tasks[i].name, name) == 0) {
            printf("Task already exists!\n");
            return;
        }
    }
    strcpy(tasks[num_tasks].name, name);
    tasks[num_tasks].priority = priority;
    tasks[num_tasks].duration = duration;
    tasks[num_tasks].start_time = 0;
    tasks[num_tasks].end_time = 0;
    num_tasks++;
}

void schedule_tasks(Task *tasks, int num_tasks) {
    int i, j, k, min_priority = MAX_PRIORITY;
    for (i = 0; i < num_tasks; i++) {
        if (tasks[i].start_time == 0) {
            for (j = 0; j < num_tasks; j++) {
                if (tasks[j].end_time > tasks[i].start_time && tasks[j].priority < min_priority) {
                    min_priority = tasks[j].priority;
                    k = j;
                }
            }
            tasks[i].start_time = tasks[k].end_time;
            tasks[k].end_time += tasks[i].duration;
        }
    }
}

void print_schedule(Task *tasks, int num_tasks) {
    int i;
    for (i = 0; i < num_tasks; i++) {
        printf("%s: %d -> %d\n", tasks[i].name, tasks[i].start_time, tasks[i].end_time);
    }
}

int main() {
    Task tasks[MAX_TASKS];
    int num_tasks = 0;

    add_task(tasks, num_tasks, "Task 1", 3, 5);
    add_task(tasks, num_tasks, "Task 2", 5, 10);
    add_task(tasks, num_tasks, "Task 3", 2, 3);

    schedule_tasks(tasks, num_tasks);

    print_schedule(tasks, num_tasks);

    return 0;
}