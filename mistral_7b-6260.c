//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#define SIZE 10

typedef struct Queue {
    int items[SIZE];
    int front;
    int rear;
} Queue;

void initializeQueue(Queue *q) {
    q->front = -1;
    q->rear = -1;
}

int isFull(Queue *q) {
    return (q->rear + 1) % SIZE == q->front;
}

int isEmpty(Queue *q) {
    return q->front == -1 && q->rear == -1;
}

void enqueue(Queue *q, int item) {
    if (isFull(q)) {
        printf("Queue is Full\n");
        return;
    }

    if (isEmpty(q)) {
        q->front = 0;
        q->rear = 0;
    }

    q->rear = (q->rear + 1) % SIZE;
    q->items[q->rear] = item;
}

int dequeue(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is Empty\n");
        return -1;
    }

    int item = q->items[q->front];

    q->front = (q->front + 1) % SIZE;

    if (q->front == q->rear) {
        q->front = -1;
        q->rear = -1;
    }

    return item;
}

void printQueue(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is Empty\n");
        return;
    }

    int i = q->front;

    do {
        printf("%d ", q->items[i]);
        i = (i + 1) % SIZE;
    } while (i != q->rear);

    printf("\n");
}

int main() {
    Queue q;
    initializeQueue(&q);

    enqueue(&q, 5);
    enqueue(&q, 10);
    enqueue(&q, 15);

    printQueue(&q);

    dequeue(&q);
    printQueue(&q);

    dequeue(&q);
    printQueue(&q);

    enqueue(&q, 20);
    printQueue(&q);

    enqueue(&q, 25);
    printQueue(&q);

    return 0;
}