//Falcon2-11B DATASET v1.0 Category: Queue Implementation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int items[MAX_SIZE];
    int front;
    int rear;
    int size;
} Queue;

void initQueue(Queue *q) {
    q->front = -1;
    q->rear = -1;
    q->size = 0;
}

void enqueue(Queue *q, int item) {
    if (q->size == MAX_SIZE) {
        printf("Queue is full\n");
        return;
    }

    if (q->rear == MAX_SIZE - 1) {
        q->rear = 0;
    }
    else {
        q->rear++;
    }

    q->items[q->rear] = item;
    q->size++;
}

int dequeue(Queue *q) {
    if (q->size == 0) {
        printf("Queue is empty\n");
        return -1;
    }

    if (q->front == q->rear) {
        q->front = q->rear = -1;
    }
    else {
        q->front++;
    }

    return q->items[q->front];
}

int peek(Queue *q) {
    if (q->size == 0) {
        printf("Queue is empty\n");
        return -1;
    }

    return q->items[q->front];
}

int size(Queue *q) {
    return q->size;
}

int main() {
    Queue myQueue;
    initQueue(&myQueue);

    enqueue(&myQueue, 1);
    enqueue(&myQueue, 2);
    enqueue(&myQueue, 3);

    printf("Items in queue: %d\n", size(&myQueue));
    printf("Peek at first item: %d\n", peek(&myQueue));

    printf("Dequeue an item: %d\n", dequeue(&myQueue));
    printf("Items in queue: %d\n", size(&myQueue));

    printf("Dequeue an item: %d\n", dequeue(&myQueue));
    printf("Items in queue: %d\n", size(&myQueue));

    return 0;
}