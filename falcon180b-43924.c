//Falcon-180B DATASET v1.0 Category: Queue Implementation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define MAX_QUEUE_SIZE 1000

typedef struct queue {
    int data[MAX_QUEUE_SIZE];
    int front;
    int rear;
} Queue;

void initQueue(Queue* q) {
    q->front = 0;
    q->rear = -1;
}

int isEmpty(Queue* q) {
    if (q->front == -1 || q->front == q->rear)
        return 1;
    else
        return 0;
}

int isFull(Queue* q) {
    if ((q->rear + 1) % MAX_QUEUE_SIZE == q->front)
        return 1;
    else
        return 0;
}

void enqueue(Queue* q, int value) {
    if (isFull(q))
        printf("Queue is full, cannot enqueue %d\n", value);
    else if (isEmpty(q)) {
        q->front = 0;
        q->rear = 0;
        q->data[q->rear] = value;
    } else {
        q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
        q->data[q->rear] = value;
    }
}

int dequeue(Queue* q) {
    int value;
    if (isEmpty(q))
        printf("Queue is empty, cannot dequeue\n");
    else if (q->front == q->rear) {
        value = q->data[q->front];
        q->front = -1;
        q->rear = -1;
    } else {
        value = q->data[q->front];
        q->front = (q->front + 1) % MAX_QUEUE_SIZE;
    }
    return value;
}

int peek(Queue* q) {
    if (isEmpty(q))
        printf("Queue is empty, cannot peek\n");
    else
        return q->data[q->front];
}

int main() {
    Queue q;
    initQueue(&q);
    enqueue(&q, 10);
    enqueue(&q, 20);
    enqueue(&q, 30);
    printf("Front element is %d\n", peek(&q));
    dequeue(&q);
    printf("Front element is %d\n", peek(&q));
    enqueue(&q, 40);
    printf("Rear element is %d\n", q.data[q.rear]);
    return 0;
}