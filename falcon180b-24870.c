//Falcon-180B DATASET v1.0 Category: Queue Implementation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 100

typedef struct {
    int data;
    bool is_full;
    bool is_empty;
} Queue;

void init(Queue* q) {
    q->is_full = false;
    q->is_empty = true;
}

bool is_full(Queue* q) {
    return q->is_full;
}

bool is_empty(Queue* q) {
    return q->is_empty;
}

void enqueue(Queue* q, int data) {
    if (is_full(q)) {
        printf("Queue is full\n");
        return;
    }
    q->data = data;
    q->is_empty = false;
}

int dequeue(Queue* q) {
    if (is_empty(q)) {
        printf("Queue is empty\n");
        return -1;
    }
    int data = q->data;
    q->data = -1;
    q->is_empty = true;
    return data;
}

int main() {
    Queue q;
    init(&q);

    enqueue(&q, 10);
    enqueue(&q, 20);
    enqueue(&q, 30);

    printf("Dequeued element: %d\n", dequeue(&q));
    printf("Dequeued element: %d\n", dequeue(&q));

    enqueue(&q, 40);
    enqueue(&q, 50);

    printf("Dequeued element: %d\n", dequeue(&q));
    printf("Dequeued element: %d\n", dequeue(&q));
    printf("Dequeued element: %d\n", dequeue(&q));
    printf("Dequeued element: %d\n", dequeue(&q));

    return 0;
}