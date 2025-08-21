//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#define MAX_QUEUE_SIZE 10

typedef struct CircularQueue {
    int items[MAX_QUEUE_SIZE];
    int front;
    int rear;
} CircularQueue;

void initializeQueue(CircularQueue *queue) {
    queue->front = 0;
    queue->rear = -1;
}

int isFull(CircularQueue *queue) {
    return (queue->rear + 1) % MAX_QUEUE_SIZE == queue->front;
}

int isEmpty(CircularQueue *queue) {
    return queue->rear == -1;
}

void enqueue(CircularQueue *queue, int item) {
    if (isFull(queue)) {
        printf("Error: Queue is full.\n");
        return;
    }

    queue->rear = (queue->rear + 1) % MAX_QUEUE_SIZE;
    queue->items[queue->rear] = item;
}

int dequeue(CircularQueue *queue) {
    if (isEmpty(queue)) {
        printf("Error: Queue is empty.\n");
        return -1;
    }

    int item = queue->items[queue->front];
    queue->front = (queue->front + 1) % MAX_QUEUE_SIZE;
    return item;
}

int main() {
    CircularQueue queue;
    initializeQueue(&queue);

    enqueue(&queue, 5);
    enqueue(&queue, 10);
    enqueue(&queue, 15);

    if (isFull(&queue)) {
        printf("Error: Queue is full.\n");
    } else {
        enqueue(&queue, 20);
    }

    printf("Dequeued: %d\n", dequeue(&queue));
    printf("Dequeued: %d\n", dequeue(&queue));
    printf("Dequeued: %d\n", dequeue(&queue));
    printf("Dequeued: %d\n", dequeue(&queue));

    if (isEmpty(&queue)) {
        printf("Queue is empty.\n");
    } else {
        printf("Dequeued: %d\n", dequeue(&queue));
    }

    if (isFull(&queue)) {
        printf("Error: Queue is full.\n");
    } else {
        enqueue(&queue, 25);
    }

    for (int i = 0; i < MAX_QUEUE_SIZE; i++) {
        if (!isEmpty(&queue) && i == queue.front) {
            continue;
        }

        printf("Queue item: %d\n", queue.items[i]);
    }

    return 0;
}