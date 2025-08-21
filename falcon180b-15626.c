//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5
#define STACK_SIZE (1024 * 1024)

typedef struct {
    pthread_t thread_id;
    int task_id;
    int priority;
} Task;

void *thread_func(void *arg)
{
    Task *task = (Task *) arg;
    printf("Thread %d executing task %d with priority %d\n", task->thread_id, task->task_id, task->priority);
    sleep(task->task_id);
    return NULL;
}

int compare_tasks(const void *a, const void *b)
{
    Task *task_a = (Task *) a;
    Task *task_b = (Task *) b;
    return task_a->priority - task_b->priority;
}

int main()
{
    Task tasks[NUM_THREADS];
    int i;

    // Initialize tasks
    for (i = 0; i < NUM_THREADS; i++) {
        tasks[i].task_id = i + 1;
        tasks[i].priority = rand() % 100;
        tasks[i].thread_id = 0;
    }

    // Sort tasks by priority
    qsort(tasks, NUM_THREADS, sizeof(Task), compare_tasks);

    // Create threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&tasks[i].thread_id, NULL, thread_func, &tasks[i]);
    }

    // Join threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(tasks[i].thread_id, NULL);
    }

    return 0;
}