//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_TASKS 100

struct task {
    int id;
    int priority;
    void (*func)(void *arg);
    void *arg;
};

struct task_queue {
    struct task tasks[MAX_TASKS];
    int head;
    int tail;
};

void task_queue_init(struct task_queue *queue) {
    queue->head = 0;
    queue->tail = -1;
}

int task_queue_is_empty(struct task_queue *queue) {
    return queue->head == queue->tail;
}

int task_queue_is_full(struct task_queue *queue) {
    return (queue->tail + 1) % MAX_TASKS == queue->head;
}

void task_queue_enqueue(struct task_queue *queue, int id, int priority, void (*func)(void *arg), void *arg) {
    if (task_queue_is_full(queue)) {
        printf("Task queue is full!\n");
        return;
    }

    queue->tail++;
    if (queue->tail >= MAX_TASKS) {
        queue->tail = 0;
    }

    struct task *task = &queue->tasks[queue->tail];
    task->id = id;
    task->priority = priority;
    task->func = func;
    task->arg = arg;

    if (task_queue_is_empty(queue)) {
        queue->head = queue->tail;
    }
}

struct task task_queue_dequeue(struct task_queue *queue) {
    if (task_queue_is_empty(queue)) {
        printf("Task queue is empty!\n");
        return (struct task) {0};
    }

    struct task task = queue->tasks[queue->head];
    queue->head++;
    if (queue->head >= MAX_TASKS) {
        queue->head = 0;
    }

    if (task_queue_is_empty(queue)) {
        queue->tail = -1;
    }

    return task;
}

void task_scheduler(void) {
    struct task_queue queue;
    task_queue_init(&queue);

    int i;
    for (i = 0; i < 10; i++) {
        task_queue_enqueue(&queue, i, i, (void (*)(void *))printf, (void *)"Task %d executed.\n");
    }

    while (!task_queue_is_empty(&queue)) {
        struct task task = task_queue_dequeue(&queue);
        task.func(task.arg);
    }
}

int main() {
    pthread_t thread_id;
    pthread_create(&thread_id, NULL, (void *(*)(void *))task_scheduler, NULL);
    pthread_join(thread_id, NULL);

    return 0;
}