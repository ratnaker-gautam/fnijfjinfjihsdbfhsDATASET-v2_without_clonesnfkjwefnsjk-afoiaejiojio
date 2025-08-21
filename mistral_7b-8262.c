//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUEUE_SIZE 10

typedef struct Queue {
    int front;
    int rear;
    int queue[MAX_QUEUE_SIZE];
} Queue;

void initQueue(Queue *q) {
    q->front = 0;
    q->rear = -1;
}

int isFull(Queue *q) {
    return (q->rear + 1) % MAX_QUEUE_SIZE == q->front;
}

int isEmpty(Queue *q) {
    return q->rear == q->front;
}

void enqueue(Queue *q, int value) {
    if (isFull(q)) {
        printf("Error: Queue is full.\n");
        return;
    }
    q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
    q->queue[q->rear] = value;
}

int dequeue(Queue *q) {
    if (isEmpty(q)) {
        printf("Error: Queue is empty.\n");
        return -1;
    }
    int value = q->queue[q->front];
    q->front = (q->front + 1) % MAX_QUEUE_SIZE;
    return value;
}

void printQueue(Queue q) {
    if (isEmpty(&q)) {
        printf("Queue is empty.\n");
        return;
    }
    printf("Queue: ");
    for (int i = q.front; i != q.rear; i = (i + 1) % MAX_QUEUE_SIZE) {
        printf("%d ", q.queue[i]);
    }
    printf("%d\n", q.queue[q.rear]);
}

int main() {
    Queue myQueue;
    initQueue(&myQueue);

    enqueue(&myQueue, 5);
    enqueue(&myQueue, 10);
    enqueue(&myQueue, 15);

    printQueue(myQueue);

    int removed = dequeue(&myQueue);
    printf("Removed: %d\n", removed);

    printQueue(myQueue);

    enqueue(&myQueue, 20);
    printQueue(myQueue);

    return 0;
}