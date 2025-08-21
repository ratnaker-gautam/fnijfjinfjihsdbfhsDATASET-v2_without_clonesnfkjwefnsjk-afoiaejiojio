//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_QUEUE_SIZE 10

typedef struct {
    int items[MAX_QUEUE_SIZE];
    int front;
    int rear;
} Queue;

void initializeQueue(Queue *q) {
    q->front = 0;
    q->rear = -1;
}

int isFull(Queue *q) {
    return (q->rear + 1) % MAX_QUEUE_SIZE == q->front;
}

int isEmpty(Queue *q) {
    return q->rear == q->front;
}

void enqueue(Queue *q, int item) {
    if (isFull(q)) {
        printf("Queue is full. Cannot enqueue %d.\n", item);
        return;
    }
    q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
    q->items[q->rear] = item;
}

int dequeue(Queue *q) {
    int item;
    if (isEmpty(q)) {
        printf("Queue is empty. Cannot dequeue.\n");
        return -1;
    }
    item = q->items[q->front];
    q->front = (q->front + 1) % MAX_QUEUE_SIZE;
    return item;
}

void printQueue(Queue q) {
    int i;
    if (isEmpty(&q)) {
        printf("Queue is empty.\n");
        return;
    }
    printf("Queue: ");
    for (i = q.front; i != q.rear; i = (i + 1) % MAX_QUEUE_SIZE) {
        printf("%d ", q.items[i]);
    }
    printf("%d\n", q.items[q.rear]);
}

int main() {
    Queue q;
    initializeQueue(&q);
    enqueue(&q, 5);
    enqueue(&q, 10);
    enqueue(&q, 15);
    printQueue(q);
    dequeue(&q);
    printQueue(q);
    enqueue(&q, 20);
    printQueue(q);
    dequeue(&q);
    dequeue(&q);
    printQueue(q);
    return 0;
}