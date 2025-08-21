//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_QUEUE_SIZE 10

typedef struct queue {
    int front;
    int rear;
    int data[MAX_QUEUE_SIZE];
} CircularQueue;

void initializeQueue(CircularQueue *q) {
    q->front = 0;
    q->rear = 0;
}

int isFull(CircularQueue *q) {
    int temp = (q->rear + 1) % MAX_QUEUE_SIZE;
    return q->rear == temp;
}

int isEmpty(CircularQueue *q) {
    return q->front == q->rear;
}

void enqueue(CircularQueue *q, int value) {
    if (isFull(q)) {
        printf("Error: Queue is full.\n");
        return;
    }

    q->rear++;
    q->data[q->rear] = value;
}

int dequeue(CircularQueue *q) {
    if (isEmpty(q)) {
        printf("Error: Queue is empty.\n");
        return -1;
    }

    int value = q->data[q->front];
    q->front++;

    if (q->front >= MAX_QUEUE_SIZE) {
        q->front = 0;
    }

    return value;
}

int main() {
    CircularQueue q;
    initializeQueue(&q);

    enqueue(&q, 5);
    enqueue(&q, 10);
    enqueue(&q, 15);

    printf("Dequeued: %d\n", dequeue(&q));
    printf("Dequeued: %d\n", dequeue(&q));

    enqueue(&q, 20);
    enqueue(&q, 25);

    printf("Queue size: %d\n", (q.rear + MAX_QUEUE_SIZE - q.front) % MAX_QUEUE_SIZE);

    while (!isEmpty(&q)) {
        printf("Dequeued: %d\n", dequeue(&q));
    }

    return 0;
}