//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TASKS 100
#define MAX_TASK_NAME_LENGTH 20

typedef struct {
    char name[MAX_TASK_NAME_LENGTH];
    time_t start_time;
    time_t end_time;
    int duration;
    int priority;
} Task;

int compare_tasks(const void *a, const void *b) {
    const Task *task_a = (const Task *)a;
    const Task *task_b = (const Task *)b;

    if (task_a->priority > task_b->priority) {
        return -1;
    } else if (task_a->priority < task_b->priority) {
        return 1;
    } else {
        return 0;
    }
}

void add_task(Task *tasks, int num_tasks, char *name, time_t start_time, time_t end_time, int duration, int priority) {
    if (num_tasks >= MAX_TASKS) {
        printf("Error: Maximum number of tasks reached.\n");
        return;
    }

    strncpy(tasks[num_tasks].name, name, MAX_TASK_NAME_LENGTH);
    tasks[num_tasks].start_time = start_time;
    tasks[num_tasks].end_time = end_time;
    tasks[num_tasks].duration = duration;
    tasks[num_tasks].priority = priority;

    num_tasks++;
}

int main() {
    Task tasks[MAX_TASKS];
    int num_tasks = 0;

    add_task(tasks, num_tasks, "Task 1", 0, 60, 60, 1);
    add_task(tasks, num_tasks, "Task 2", 60, 120, 60, 2);
    add_task(tasks, num_tasks, "Task 3", 120, 180, 60, 3);

    qsort(tasks, num_tasks, sizeof(Task), compare_tasks);

    for (int i = 0; i < num_tasks; i++) {
        printf("%s: %s - %s (%d minutes)\n", tasks[i].name, ctime(&tasks[i].start_time), ctime(&tasks[i].end_time), tasks[i].duration);
    }

    return 0;
}