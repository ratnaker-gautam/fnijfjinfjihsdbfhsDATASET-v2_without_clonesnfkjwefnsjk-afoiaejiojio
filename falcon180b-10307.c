//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 10
#define STACK_SIZE 1024

int task_queue[NUM_THREADS];
int queue_size = 0;
int queue_front = 0;
int queue_rear = -1;

void enqueue(int task) {
    if (queue_size == NUM_THREADS) {
        printf("Queue is full.\n");
        return;
    }
    if (queue_rear == NUM_THREADS - 1) {
        queue_rear = 0;
    } else {
        queue_rear++;
    }
    task_queue[queue_rear] = task;
    queue_size++;
}

int dequeue() {
    if (queue_size == 0) {
        printf("Queue is empty.\n");
        return -1;
    }
    int task = task_queue[queue_front];
    if (queue_front == NUM_THREADS - 1) {
        queue_front = 0;
    } else {
        queue_front++;
    }
    queue_size--;
    return task;
}

void *thread_func(void *param) {
    int task = (int) param;
    printf("Thread %d executing task %d\n", task, task);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int i;
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) i);
    }
    int choice;
    while (1) {
        printf("Enter your choice:\n");
        printf("1. Enqueue task\n");
        printf("2. Dequeue task\n");
        printf("3. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            int task;
            printf("Enter task to enqueue: ");
            scanf("%d", &task);
            enqueue(task);
            break;
        case 2:
            int dequeued_task = dequeue();
            if (dequeued_task!= -1) {
                printf("Dequeued task %d\n", dequeued_task);
            }
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    }
    return 0;
}