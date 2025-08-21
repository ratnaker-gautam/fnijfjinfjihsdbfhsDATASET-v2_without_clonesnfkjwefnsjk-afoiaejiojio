//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_TASKS 100

struct task {
    int id;
    int priority;
    void (*function)(void *);
    void *argument;
};

struct task_queue {
    struct task tasks[MAX_TASKS];
    int front;
    int rear;
};

void init_task_queue(struct task_queue *queue) {
    queue->front = 0;
    queue->rear = -1;
}

int is_task_queue_empty(struct task_queue *queue) {
    return queue->rear == -1;
}

int is_task_queue_full(struct task_queue *queue) {
    return queue->rear == MAX_TASKS - 1;
}

void enqueue_task(struct task_queue *queue, int id, int priority, void (*function)(void *), void *argument) {
    if (is_task_queue_full(queue)) {
        printf("Error: Task queue is full\n");
        return;
    }

    queue->rear++;
    queue->tasks[queue->rear].id = id;
    queue->tasks[queue->rear].priority = priority;
    queue->tasks[queue->rear].function = function;
    queue->tasks[queue->rear].argument = argument;
}

struct task dequeue_task(struct task_queue *queue) {
    if (is_task_queue_empty(queue)) {
        printf("Error: Task queue is empty\n");
        return (struct task){0, 0, NULL, NULL};
    }

    struct task task = queue->tasks[queue->front];
    queue->front++;

    return task;
}

void execute_task(void *argument) {
    struct task task = *(struct task *)argument;
    task.function(task.argument);
}

int main() {
    struct task_queue task_queue;
    init_task_queue(&task_queue);

    enqueue_task(&task_queue, 1, 3, (void (*)(void *))execute_task, (void *)&task_queue.tasks[0]);
    enqueue_task(&task_queue, 2, 2, (void (*)(void *))execute_task, (void *)&task_queue.tasks[1]);
    enqueue_task(&task_queue, 3, 1, (void (*)(void *))execute_task, (void *)&task_queue.tasks[2]);

    while (!is_task_queue_empty(&task_queue)) {
        struct task task = dequeue_task(&task_queue);
        task.function(task.argument);
    }

    return 0;
}