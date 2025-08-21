//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_TASKS 10
#define STACK_SIZE 1024

typedef struct task {
    void (*func)(void *);
    void *arg;
    int priority;
} task_t;

typedef struct task_queue {
    task_t tasks[MAX_TASKS];
    int front;
    int rear;
} task_queue_t;

void task_queue_init(task_queue_t *queue) {
    queue->front = 0;
    queue->rear = -1;
}

int task_queue_push(task_queue_t *queue, task_t task) {
    if (queue->rear >= MAX_TASKS - 1) {
        return -1;
    }
    queue->rear++;
    queue->tasks[queue->rear] = task;
    return 0;
}

task_t task_queue_pop(task_queue_t *queue) {
    task_t task;
    if (queue->front >= queue->rear) {
        return (task_t){0};
    }
    task = queue->tasks[queue->front];
    queue->front++;
    return task;
}

void *task_thread(void *arg) {
    task_t task = *(task_t *)arg;
    task.func(task.arg);
    free(arg);
    return NULL;
}

int task_compare(const void *a, const void *b) {
    const task_t *task_a = a;
    const task_t *task_b = b;
    return task_a->priority - task_b->priority;
}

void task_scheduler() {
    task_queue_t queue;
    task_queue_init(&queue);
    while (1) {
        task_t task = task_queue_pop(&queue);
        if (task.func == NULL) {
            continue;
        }
        pthread_t thread;
        pthread_create(&thread, NULL, task_thread, &task);
        pthread_detach(thread);
    }
}

int main() {
    task_scheduler();
    return 0;
}