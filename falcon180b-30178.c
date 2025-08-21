//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define MAX_TASKS 100
#define MAX_PRIORITY 10
#define MAX_NAME_LENGTH 20

typedef struct task {
    char name[MAX_NAME_LENGTH];
    int priority;
    void (*function)(void *);
    void *parameter;
} Task;

void *run_task(void *param) {
    Task *task = (Task *) param;
    printf("Running task %s with priority %d\n", task->name, task->priority);
    (*task->function)(task->parameter);
    return NULL;
}

int compare_priority(const void *a, const void *b) {
    Task *task_a = (Task *) a;
    Task *task_b = (Task *) b;
    return task_a->priority - task_b->priority;
}

int main() {
    int i, j;
    Task tasks[MAX_TASKS];
    pthread_t threads[MAX_TASKS];

    // Initialize tasks
    for (i = 0; i < MAX_TASKS; i++) {
        strcpy(tasks[i].name, "Task");
        tasks[i].priority = i % MAX_PRIORITY;
        tasks[i].function = &run_task;
        tasks[i].parameter = (void *) i;
    }

    // Sort tasks by priority
    qsort(tasks, MAX_TASKS, sizeof(Task), compare_priority);

    // Run tasks
    for (i = 0; i < MAX_TASKS; i++) {
        pthread_create(&threads[i], NULL, &run_task, (void *) &tasks[i]);
        sleep(1);
    }

    // Join threads
    for (i = 0; i < MAX_TASKS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}