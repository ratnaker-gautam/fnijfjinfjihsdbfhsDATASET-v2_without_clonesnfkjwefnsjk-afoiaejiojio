//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_QUEUE_SIZE 10

typedef struct {
    int data[MAX_QUEUE_SIZE];
    int front;
    int rear;
} CircularQueue;

void initializeQueue(CircularQueue *queue) {
    queue->front = -1;
    queue->rear = -1;
}

int isFull(CircularQueue *queue) {
    return ((queue->rear + 1) % MAX_QUEUE_SIZE == queue->front);
}

int isEmpty(CircularQueue *queue) {
    return (queue->front == -1 && queue->rear == -1);
}

void enqueue(CircularQueue *queue, int data) {
    if (isFull(queue)) {
        printf("Queue is full. Cannot enqueue %d.\n", data);
        return;
    }

    if (isEmpty(queue)) {
        queue->front = 0;
    }

    queue->rear = (queue->rear + 1) % MAX_QUEUE_SIZE;
    queue->data[queue->rear] = data;
}

int dequeue(CircularQueue *queue) {
    int data;

    if (isEmpty(queue)) {
        printf("Queue is empty. Cannot dequeue.\n");
        return -1;
    }

    data = queue->data[queue->front];

    if (queue->front == queue->rear) {
        initializeQueue(queue);
    } else {
        queue->front = (queue->front + 1) % MAX_QUEUE_SIZE;
    }

    return data;
}

void printQueue(CircularQueue *queue) {
    int i;

    if (isEmpty(queue)) {
        printf("Queue is empty.\n");
        return;
    }

    printf("Queue: ");
    for (i = queue->front; i != queue->rear; i = (i + 1) % MAX_QUEUE_SIZE) {
        printf("%d ", queue->data[i]);
    }
    printf("%d\n", queue->data[queue->rear]);
}

int main() {
    CircularQueue queue;
    int i;

    initializeQueue(&queue);

    for (i = 0; i < 11; i++) {
        enqueue(&queue, i);
        printQueue(&queue);
    }

    for (i = 0; i < 4; i++) {
        printf("Dequeued: %d\n", dequeue(&queue));
        printQueue(&queue);
    }

    return 0;
}