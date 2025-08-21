//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUEUE_SIZE 10

typedef struct Queue {
    int items[MAX_QUEUE_SIZE];
    int front;
    int rear;
} queue_t;

void initQueue(queue_t *queue) {
    queue->front = -1;
    queue->rear = -1;
}

int isFull(queue_t *queue) {
    return (queue->rear + 1) % MAX_QUEUE_SIZE == queue->front;
}

int enqueue(queue_t *queue, int item) {
    if (isFull(queue)) {
        printf("Error: Queue is full.\n");
        return 0;
    }

    if (queue->front == -1) {
        queue->front = 0;
    }

    queue->rear = (queue->rear + 1) % MAX_QUEUE_SIZE;
    queue->items[queue->rear] = item;

    return 1;
}

int dequeue(queue_t *queue, int *item) {
    if (queue->front == -1) {
        printf("Error: Queue is empty.\n");
        return 0;
    }

    *item = queue->items[queue->front];

    if (queue->rear == -1) {
        queue->front = -1;
        queue->rear = -1;
    } else {
        queue->front = (queue->front + 1) % MAX_QUEUE_SIZE;
    }

    return 1;
}

int printQueue(queue_t *queue) {
    int i;

    if (queue->front == -1) {
        printf("Error: Queue is empty.\n");
        return 0;
    }

    printf("Queue contents: ");

    for (i = queue->front; i != queue->rear; i = (i + 1) % MAX_QUEUE_SIZE) {
        printf("%d ", queue->items[i]);
    }

    printf("%d\n", queue->items[queue->rear]);

    return 1;
}

int main() {
    queue_t myQueue;
    int i;

    initQueue(&myQueue);

    for (i = 0; i < 12; i++) {
        enqueue(&myQueue, i);
        printQueue(&myQueue);
    }

    while (dequeue(&myQueue, &i) > 0) {
        printf("Dequeued: %d\n", i);
    }

    return 0;
}