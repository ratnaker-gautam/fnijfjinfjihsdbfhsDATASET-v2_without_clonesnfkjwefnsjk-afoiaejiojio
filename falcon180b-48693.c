//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define MAX_TASKS 10
#define MAX_PRIORITY 3

typedef struct task {
    int id;
    int priority;
    int duration;
    int start_time;
    int end_time;
} Task;

void task_execute(void *arg) {
    Task *task = (Task *) arg;
    int start_time = task->start_time;
    int end_time = task->end_time;
    int duration = task->duration;

    printf("Task %d started at %d and ended at %d\n", task->id, start_time, end_time);
    printf("Task %d took %d time units to complete\n", task->id, duration);
}

int compare_priority(const void *a, const void *b) {
    Task *task1 = (Task *) a;
    Task *task2 = (Task *) b;

    if (task1->priority > task2->priority) {
        return -1;
    } else if (task1->priority < task2->priority) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    Task tasks[MAX_TASKS];
    int num_tasks = 0;
    int i;

    // Initialize tasks
    for (i = 0; i < MAX_TASKS; i++) {
        tasks[i].id = i + 1;
        tasks[i].priority = rand() % MAX_PRIORITY + 1;
        tasks[i].duration = rand() % 10 + 1;
    }

    // Sort tasks by priority
    qsort(tasks, MAX_TASKS, sizeof(Task), compare_priority);

    // Execute tasks
    for (i = 0; i < MAX_TASKS; i++) {
        pthread_t thread_id;
        int start_time = i * (tasks[i].duration + 1);
        int end_time = (i + 1) * (tasks[i].duration + 1) - 1;

        pthread_create(&thread_id, NULL, task_execute, &tasks[i]);
        printf("Task %d started at %d and ended at %d\n", tasks[i].id, start_time, end_time);
    }

    // Wait for tasks to finish
    for (i = 0; i < MAX_TASKS; i++) {
        pthread_join(NULL, NULL);
    }

    return 0;
}