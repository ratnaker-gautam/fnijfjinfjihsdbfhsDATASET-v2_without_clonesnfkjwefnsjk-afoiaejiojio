//Falcon2-11B DATASET v1.0 Category: Queue Implementation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define MAX_QUEUE_SIZE 10

// Queue data structure
typedef struct {
    int data[MAX_QUEUE_SIZE];
    int front;
    int rear;
} Queue;

// Queue functions
void enqueue(Queue* q, int data) {
    if (q->rear == MAX_QUEUE_SIZE - 1) {
        printf("Queue is full.\n");
        return;
    }

    q->rear++;
    q->data[q->rear] = data;
}

int dequeue(Queue* q) {
    if (q->front == -1) {
        printf("Queue is empty.\n");
        return -1;
    }

    int data = q->data[q->front];
    q->front++;

    return data;
}

int main() {
    Queue q;
    q.front = -1;
    q.rear = -1;

    enqueue(&q, 1);
    enqueue(&q, 2);
    enqueue(&q, 3);
    enqueue(&q, 4);
    enqueue(&q, 5);

    printf("Dequeued: %d\n", dequeue(&q));
    printf("Dequeued: %d\n", dequeue(&q));
    printf("Dequeued: %d\n", dequeue(&q));

    return 0;
}