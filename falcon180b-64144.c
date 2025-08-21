//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TASKS 100
#define MAX_PRIORITY 10

typedef struct task {
    int id;
    int priority;
    time_t start_time;
    time_t end_time;
    int duration;
    int is_completed;
} Task;

void initialize_tasks(Task tasks[]) {
    int i;
    for (i = 0; i < MAX_TASKS; i++) {
        tasks[i].id = i + 1;
        tasks[i].priority = rand() % MAX_PRIORITY + 1;
        tasks[i].start_time = rand() % 24 * 60 * 60;
        tasks[i].end_time = tasks[i].start_time + rand() % 24 * 60 * 60;
        tasks[i].duration = rand() % 24 * 60 * 60;
        tasks[i].is_completed = 0;
    }
}

int compare_tasks(const void *a, const void *b) {
    const Task *task_a = a;
    const Task *task_b = b;
    if (task_a->priority > task_b->priority) {
        return -1;
    } else if (task_a->priority < task_b->priority) {
        return 1;
    } else {
        return 0;
    }
}

void print_tasks(Task tasks[]) {
    int i;
    for (i = 0; i < MAX_TASKS; i++) {
        printf("%d: %d - %s\n", tasks[i].id, tasks[i].start_time, ctime(&tasks[i].start_time));
    }
}

int main() {
    srand(time(NULL));
    Task tasks[MAX_TASKS];
    initialize_tasks(tasks);
    qsort(tasks, MAX_TASKS, sizeof(Task), compare_tasks);
    print_tasks(tasks);
    return 0;
}