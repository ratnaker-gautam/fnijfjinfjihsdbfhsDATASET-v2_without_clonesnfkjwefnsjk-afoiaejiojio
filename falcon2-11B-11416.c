//Falcon2-11B DATASET v1.0 Category: Queue Implementation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

#define MAX_QUEUE_SIZE 100

struct Queue {
    int size;
    int front;
    int rear;
    int *elements;
};

typedef struct Queue Queue;

Queue *createQueue() {
    Queue *q = (Queue *)malloc(sizeof(Queue));
    if (q == NULL) {
        printf("Memory allocation failed.\n");
        return NULL;
    }
    q->size = 0;
    q->front = -1;
    q->rear = -1;
    q->elements = (int *)malloc(MAX_QUEUE_SIZE * sizeof(int));
    if (q->elements == NULL) {
        printf("Memory allocation failed.\n");
        free(q);
        return NULL;
    }
    return q;
}

void enqueue(Queue *q, int data) {
    if (q->size == MAX_QUEUE_SIZE) {
        printf("Queue is full.\n");
        return;
    }
    if (q->front == -1) {
        q->front = 0;
        q->rear = 0;
    } else {
        q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
    }
    q->elements[q->rear] = data;
    q->size++;
}

int dequeue(Queue *q) {
    if (q->size == 0) {
        printf("Queue is empty.\n");
        return -1;
    }
    int data = q->elements[q->front];
    if (q->front == q->rear) {
        q->front = -1;
        q->rear = -1;
    } else {
        q->front = (q->front + 1) % MAX_QUEUE_SIZE;
    }
    q->size--;
    return data;
}

void printQueue(Queue *q) {
    if (q->size == 0) {
        printf("Queue is empty.\n");
        return;
    }
    printf("Queue elements: ");
    for (int i = q->front; i!= q->rear; i = (i + 1) % MAX_QUEUE_SIZE) {
        printf("%d ", q->elements[i]);
    }
    printf("\n");
}

int main() {
    Queue *q = createQueue();
    if (q == NULL) {
        return 1;
    }

    enqueue(q, 1);
    enqueue(q, 2);
    enqueue(q, 3);
    printQueue(q);

    printf("Dequeued element: %d\n", dequeue(q));

    printQueue(q);

    destroyQueue(q);

    return 0;
}

void destroyQueue(Queue *q) {
    free(q->elements);
    free(q);
}