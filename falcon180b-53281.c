//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5
#define STACK_SIZE 1024 * 10

typedef struct {
    int id;
    char name[20];
    int priority;
} task_t;

void *thread_function(void *param) {
    task_t *task = (task_t *) param;
    printf("Thread %d (%s) started with priority %d\n", task->id, task->name, task->priority);
    sleep(task->priority);
    printf("Thread %d (%s) finished\n", task->id, task->name);
    return NULL;
}

int compare_priority(const void *a, const void *b) {
    task_t *task_a = (task_t *) a;
    task_t *task_b = (task_t *) b;
    return task_a->priority - task_b->priority;
}

int main() {
    task_t tasks[NUM_THREADS];
    int i;

    for (i = 0; i < NUM_THREADS; i++) {
        tasks[i].id = i + 1;
        sprintf(tasks[i].name, "Thread %d", i + 1);
        tasks[i].priority = rand() % 10 + 1;
    }

    qsort(tasks, NUM_THREADS, sizeof(task_t), compare_priority);

    pthread_t threads[NUM_THREADS];
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_function, &tasks[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}