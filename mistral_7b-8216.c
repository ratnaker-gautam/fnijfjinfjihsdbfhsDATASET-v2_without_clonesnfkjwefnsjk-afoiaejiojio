//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#define MAX_QUEUE_SIZE 10

typedef struct queue {
    int front;
    int rear;
    int arr[MAX_QUEUE_SIZE];
} queue;

void enqueue(queue *q, int data) {
    if (is_full(q)) {
        printf("Queue is full. Cannot enqueue %d.\n", data);
        return;
    }

    q->arr[q->rear] = data;
    q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
}

int dequeue(queue *q) {
    if (is_empty(q)) {
        printf("Queue is empty. Cannot dequeue.\n");
        return -1;
    }

    int data = q->arr[q->front];
    q->front = (q->front + 1) % MAX_QUEUE_SIZE;
    return data;
}

int peek(queue *q) {
    if (is_empty(q)) {
        printf("Queue is empty. Cannot peek.\n");
        return -1;
    }

    return q->arr[q->front];
}

int is_empty(queue *q) {
    return q->front == q->rear;
}

int is_full(queue *q) {
    return ((q->rear + 1) % MAX_QUEUE_SIZE) == q->front;
}

int main() {
    queue q;
    memset(&q, 0, sizeof(queue));

    enqueue(&q, 5);
    enqueue(&q, 10);
    enqueue(&q, 15);

    printf("Peek: %d\n", peek(&q));
    printf("Dequeue: %d\n", dequeue(&q));
    printf("Peek: %d\n", peek(&q));

    enqueue(&q, 20); // This should print a warning message.

    while (!is_empty(&q)) {
        int data = dequeue(&q);
        printf("Dequeued: %d\n", data);
    }

    return 0;
}