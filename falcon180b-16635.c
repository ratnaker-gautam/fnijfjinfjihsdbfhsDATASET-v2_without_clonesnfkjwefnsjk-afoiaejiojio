//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

#define MAX_TASKS 20
#define MAX_PRIORITIES 5
#define MAX_DELAY 1000

typedef struct {
    int id;
    int priority;
    int delay;
    int period;
    int burst_time;
    int remaining_time;
} Task;

void init_tasks(Task* tasks) {
    int i;

    for (i = 0; i < MAX_TASKS; i++) {
        tasks[i].id = i + 1;
        tasks[i].priority = rand() % MAX_PRIORITIES + 1;
        tasks[i].delay = rand() % MAX_DELAY;
        tasks[i].period = rand() % MAX_DELAY;
        tasks[i].burst_time = rand() % MAX_DELAY;
        tasks[i].remaining_time = tasks[i].delay;
    }
}

int compare_tasks(const void* a, const void* b) {
    const Task* task_a = (const Task*) a;
    const Task* task_b = (const Task*) b;

    if (task_a->priority > task_b->priority) {
        return 1;
    } else if (task_a->priority < task_b->priority) {
        return -1;
    } else {
        return 0;
    }
}

void print_tasks(Task* tasks) {
    int i;

    for (i = 0; i < MAX_TASKS; i++) {
        printf("Task %d: Priority %d, Delay %d, Period %d, Burst time %d, Remaining time %d\n",
               tasks[i].id, tasks[i].priority, tasks[i].delay, tasks[i].period, tasks[i].burst_time, tasks[i].remaining_time);
    }
}

void run_tasks(Task* tasks) {
    int i;

    qsort(tasks, MAX_TASKS, sizeof(Task), compare_tasks);

    for (i = 0; i < MAX_TASKS; i++) {
        if (tasks[i].remaining_time > 0) {
            printf("Running task %d\n", tasks[i].id);
            tasks[i].remaining_time--;
        } else {
            printf("Task %d completed\n", tasks[i].id);
            tasks[i].remaining_time = tasks[i].period;
        }
    }
}

int main() {
    Task tasks[MAX_TASKS];

    init_tasks(tasks);
    print_tasks(tasks);
    run_tasks(tasks);

    return 0;
}