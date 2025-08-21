//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    int front, rear;
    int arr[MAX_SIZE];
} queue;

void init(queue *q) {
    q->front = q->rear = -1;
}

int is_full(queue *q) {
    return (q->rear + 1) % MAX_SIZE == q->front;
}

int is_empty(queue *q) {
    return q->front == q->rear;
}

void enqueue(queue *q, int data) {
    if (is_full(q)) {
        printf("Queue Overflow\n");
        return;
    }

    q->rear = (q->rear + 1) % MAX_SIZE;
    q->arr[q->rear] = data;
}

int dequeue(queue *q) {
    if (is_empty(q)) {
        printf("Queue Underflow\n");
        return -1;
    }

    int data = q->arr[q->front];

    q->front = (q->front + 1) % MAX_SIZE;

    return data;
}

void print_queue(queue *q) {
    if (is_empty(q)) {
        printf("Queue is empty\n");
        return;
    }

    int i = q->front + 1;

    printf("Queue: ");

    do {
        printf("%d ", q->arr[i]);
        i = (i + 1) % MAX_SIZE;
    } while (i != q->rear);

    printf("\n");
}

void main() {
    queue q;
    init(&q);

    enqueue(&q, 10);
    enqueue(&q, 20);
    enqueue(&q, 30);
    enqueue(&q, 40);

    print_queue(&q);

    dequeue(&q);
    dequeue(&q);

    print_queue(&q);
}