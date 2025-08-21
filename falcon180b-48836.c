//Falcon-180B DATASET v1.0 Category: Queue Implementation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int front, rear;
    char data[MAX_SIZE];
} Queue;

void init(Queue *q) {
    q->front = -1;
    q->rear = -1;
}

int is_empty(Queue *q) {
    return q->front == -1 && q->rear == -1;
}

int is_full(Queue *q) {
    return q->rear == MAX_SIZE - 1;
}

void enqueue(Queue *q, char c) {
    if (is_full(q)) {
        printf("Queue is full\n");
        return;
    }
    if (is_empty(q)) {
        q->front = 0;
        q->rear = 0;
    } else {
        q->rear++;
    }
    q->data[q->rear] = c;
}

char dequeue(Queue *q) {
    if (is_empty(q)) {
        printf("Queue is empty\n");
        return '\0';
    }
    char c = q->data[q->front];
    if (q->front == q->rear) {
        q->front = -1;
        q->rear = -1;
    } else {
        q->front++;
    }
    return c;
}

void display(Queue *q) {
    if (is_empty(q)) {
        printf("Queue is empty\n");
        return;
    }
    printf("Queue elements are: ");
    for (int i = q->front; i <= q->rear; i++) {
        printf("%c ", q->data[i]);
    }
    printf("\n");
}

int main() {
    Queue q;
    init(&q);
    enqueue(&q, 'a');
    enqueue(&q, 'b');
    enqueue(&q, 'c');
    display(&q);
    dequeue(&q);
    display(&q);
    enqueue(&q, 'd');
    display(&q);
    dequeue(&q);
    dequeue(&q);
    display(&q);
    return 0;
}