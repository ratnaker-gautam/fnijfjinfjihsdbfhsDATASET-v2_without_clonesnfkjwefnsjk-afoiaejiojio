//Falcon-180B DATASET v1.0 Category: Queue Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct {
    int data;
    int priority;
} node;

typedef struct {
    node *items[MAX_SIZE];
    int front, rear;
} queue;

queue *createQueue() {
    queue *q = (queue *)malloc(sizeof(queue));
    if (q == NULL) {
        printf("Error: Memory allocation failed\n");
        exit(1);
    }
    q->front = -1;
    q->rear = -1;
    for (int i = 0; i < MAX_SIZE; i++) {
        q->items[i] = NULL;
    }
    return q;
}

void enqueue(queue *q, int data, int priority) {
    node *newNode = (node *)malloc(sizeof(node));
    if (newNode == NULL) {
        printf("Error: Memory allocation failed\n");
        exit(1);
    }
    newNode->data = data;
    newNode->priority = priority;
    if (q->rear == MAX_SIZE - 1) {
        printf("Error: Queue is full\n");
        exit(1);
    } else {
        q->rear++;
        q->items[q->rear] = newNode;
    }
}

void dequeue(queue *q) {
    if (q->front == -1 || q->front > q->rear) {
        printf("Error: Queue is empty\n");
        exit(1);
    } else {
        node *delNode = q->items[q->front];
        q->front++;
        free(delNode);
    }
}

void display(queue *q) {
    if (q->front == -1 || q->front > q->rear) {
        printf("Queue is empty\n");
    } else {
        printf("Queue: ");
        for (int i = q->front; i <= q->rear; i++) {
            printf("%d ", q->items[i]->data);
        }
        printf("\n");
    }
}

int main() {
    queue *q = createQueue();
    enqueue(q, 1, 1);
    enqueue(q, 2, 2);
    enqueue(q, 3, 3);
    display(q);
    dequeue(q);
    display(q);
    dequeue(q);
    display(q);
    dequeue(q);
    display(q);
    return 0;
}