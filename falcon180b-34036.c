//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TASKS 10

typedef struct {
    char name[20];
    int priority;
    int period;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Task;

void init_task(Task *task, char *name, int priority, int period, int burst_time) {
    strcpy(task->name, name);
    task->priority = priority;
    task->period = period;
    task->burst_time = burst_time;
    task->waiting_time = 0;
    task->turnaround_time = 0;
}

int compare_priority(const void *a, const void *b) {
    Task *task_a = (Task *) a;
    Task *task_b = (Task *) b;

    if (task_a->priority > task_b->priority) {
        return 1;
    } else if (task_a->priority < task_b->priority) {
        return -1;
    } else {
        return 0;
    }
}

int main() {
    Task tasks[MAX_TASKS];
    int num_tasks = 0;

    init_task(&tasks[num_tasks++], "Task A", 3, 4, 2);
    init_task(&tasks[num_tasks++], "Task B", 2, 2, 3);
    init_task(&tasks[num_tasks++], "Task C", 1, 1, 5);

    qsort(tasks, num_tasks, sizeof(Task), compare_priority);

    printf("Task\tPriority\tPeriod\tBurst Time\n");
    for (int i = 0; i < num_tasks; i++) {
        printf("%s\t%d\t%d\t%d\n", tasks[i].name, tasks[i].priority, tasks[i].period, tasks[i].burst_time);
    }

    return 0;
}