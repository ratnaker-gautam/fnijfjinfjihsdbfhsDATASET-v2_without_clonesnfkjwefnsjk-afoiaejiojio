//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#define SIZE 5

typedef struct CircularQueue {
    int data[SIZE];
    int front;
    int rear;
} CircularQueue;

void initializeQueue(CircularQueue *queue) {
    queue->front = queue->rear = -1;
}

int isFull(CircularQueue *queue) {
    return (queue->rear + 1) % SIZE == queue->front;
}

int isEmpty(CircularQueue *queue) {
    return queue->front == queue->rear;
}

void enqueue(CircularQueue *queue, int value) {
    if (isFull(queue)) {
        printf("Queue is full! Cannot enqueue %d.\n", value);
        return;
    }

    if (isEmpty(queue)) {
        queue->front = 0;
    }

    queue->rear = (queue->rear + 1) % SIZE;
    queue->data[queue->rear] = value;
}

int dequeue(CircularQueue *queue) {
    int value;

    if (isEmpty(queue)) {
        printf("Queue is empty! Cannot dequeue.\n");
        return -1;
    }

    value = queue->data[queue->front];

    if (queue->rear == queue->front) {
        initializeQueue(queue);
    } else {
        queue->front = (queue->front + 1) % SIZE;
    }

    return value;
}

int main() {
    CircularQueue queue;
    initializeQueue(&queue);

    enqueue(&queue, 5);
    enqueue(&queue, 10);
    enqueue(&queue, 15);
    enqueue(&queue, 20);
    enqueue(&queue, 25);

    printf("Dequeued: %d\n", dequeue(&queue));
    printf("Dequeued: %d\n", dequeue(&queue));
    printf("Dequeued: %d\n", dequeue(&queue));
    printf("Dequeued: %d\n", dequeue(&queue));
    printf("Dequeued: %d\n", dequeue(&queue));

    printf("Queue is empty? %d\n", isEmpty(&queue));

    return 0;
}