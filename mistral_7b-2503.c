//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#define MAX_SIZE 100

typedef struct queue {
    int data[MAX_SIZE];
    int rear;
    int front;
} Queue;

void initializeQueue(Queue *q) {
    q->front = 0;
    q->rear = -1;
}

int isFull(Queue *q) {
    return (q->rear + 1) % MAX_SIZE == q->front;
}

int isEmpty(Queue *q) {
    return q->front == q->rear;
}

void enqueue(Queue *q, int value) {
    if (isFull(q)) {
        printf("Queue is full!\n");
        return;
    }
    q->rear++;
    q->data[q->rear] = value;
}

int dequeue(Queue *q) {
    int value;
    if (isEmpty(q)) {
        printf("Queue is empty!\n");
        return -1;
    }
    value = q->data[q->front];
    q->front++;
    if (q->front >= MAX_SIZE) {
        q->front = 0;
    }
    return value;
}

void printQueue(Queue *q) {
    int i;
    if (isEmpty(q)) {
        printf("Queue is empty.\n");
        return;
    }
    printf("Queue elements: ");
    for (i = q->front; i != q->rear; i = (i + 1) % MAX_SIZE) {
        printf("%d ", q->data[i]);
    }
    printf("%d\n", q->data[q->rear]);
}

int main() {
    Queue q;
    int i;

    initializeQueue(&q);

    for (i = 0; i < MAX_SIZE / 2; i++) {
        enqueue(&q, i);
    }

    printf("Enqueued elements: ");
    for (i = 0; i <= q.rear; i++) {
        printf("%d ", q.data[i]);
    }
    printf("\n");

    for (i = 0; i < 5; i++) {
        printf("Dequeued element: %d\n", dequeue(&q));
    }

    printQueue(&q);

    return 0;
}