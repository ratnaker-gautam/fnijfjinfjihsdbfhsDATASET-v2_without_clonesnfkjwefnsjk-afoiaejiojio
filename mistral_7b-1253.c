//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUEUE_SIZE 100

typedef struct {
    int front;
    int rear;
    int data[MAX_QUEUE_SIZE];
} Queue;

void initializeQueue(Queue *q) {
    q->front = 0;
    q->rear = -1;
}

int isQueueFull(Queue *q) {
    return (q->rear + 1) % MAX_QUEUE_SIZE == q->front;
}

int isQueueEmpty(Queue *q) {
    return q->front == q->rear + 1;
}

void enqueue(Queue *q, int item) {
    if (isQueueFull(q)) {
        printf("Queue is full. Cannot enqueue %d.\n", item);
        return;
    }
    q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
    q->data[q->rear] = item;
}

int dequeue(Queue *q) {
    if (isQueueEmpty(q)) {
        printf("Queue is empty. Cannot dequeue.\n");
        return -1;
    }
    int item = q->data[q->front];
    q->front = (q->front + 1) % MAX_QUEUE_SIZE;
    return item;
}

void printQueue(Queue *q) {
    if (isQueueEmpty(q)) {
        printf("Queue is empty.\n");
        return;
    }
    printf("Queue: ");
    for (int i = q->front; i != q->rear; i = (i + 1) % MAX_QUEUE_SIZE) {
        printf("%d ", q->data[i]);
    }
    printf("%d\n", q->data[q->rear]);
}

void main() {
    Queue q;
    initializeQueue(&q);

    enqueue(&q, 5);
    enqueue(&q, 10);
    enqueue(&q, 15);

    printQueue(&q);

    int dequeuedItem = dequeue(&q);
    printf("Dequeued: %d\n", dequeuedItem);

    printQueue(&q);

    enqueue(&q, 20);
    printQueue(&q);
}