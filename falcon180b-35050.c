//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_TASKS 10

typedef struct task {
    void (*function)(void *arg);
    void *arg;
    int priority;
} Task;

typedef struct task_queue {
    Task tasks[MAX_TASKS];
    int front;
    int rear;
} TaskQueue;

void enqueue(TaskQueue *queue, Task task) {
    if ((queue->rear + 1) % MAX_TASKS == queue->front) {
        printf("Task Queue is full\n");
        return;
    }
    queue->rear = (queue->rear + 1) % MAX_TASKS;
    queue->tasks[queue->rear] = task;
}

Task dequeue(TaskQueue *queue) {
    if (queue->front == -1) {
        printf("Task Queue is empty\n");
        return (Task){NULL, NULL, 0};
    }
    Task task = queue->tasks[queue->front];
    queue->front = (queue->front + 1) % MAX_TASKS;
    return task;
}

void execute_tasks(TaskQueue *queue) {
    while (1) {
        Task task = dequeue(queue);
        if (task.function == NULL) {
            break;
        }
        task.function(task.arg);
    }
}

void *thread_func(void *arg) {
    TaskQueue *queue = (TaskQueue *)arg;
    execute_tasks(queue);
    return NULL;
}

int main() {
    TaskQueue queue;
    queue.front = queue.rear = -1;

    pthread_t threads[MAX_TASKS];

    for (int i = 0; i < MAX_TASKS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &queue);
    }

    for (int i = 0; i < MAX_TASKS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}