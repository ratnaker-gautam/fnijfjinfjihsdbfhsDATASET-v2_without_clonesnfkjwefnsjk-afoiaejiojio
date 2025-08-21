//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUEUE_SIZE 10

// Define the Queue structure
typedef struct Queue {
    int front;
    int rear;
    int queue_array[MAX_QUEUE_SIZE];
} Queue;

// Initialize the Queue
void initializeQueue(Queue *q) {
    q->front = -1;
    q->rear = -1;
}

// Check if the Queue is empty
int isEmptyQueue(Queue *q) {
    return (q->front == -1 && q->rear == -1);
}

// Add an element to the Queue
void enqueue(Queue *q, int item) {
    if ((q->rear + 1) % MAX_QUEUE_SIZE == q->front) {
        printf("Queue is full!\n");
        return;
    }

    q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
    q->queue_array[q->rear] = item;

    if (q->front == -1) {
        q->front = q->rear;
    }
}

// Remove an element from the Queue
int dequeue(Queue *q) {
    if (isEmptyQueue(q)) {
        printf("Queue is empty!\n");
        return -1;
    }

    int item = q->queue_array[q->front];

    q->front = (q->front + 1) % MAX_QUEUE_SIZE;

    if (q->front == q->rear) {
        q->front = q->rear = -1;
    }

    return item;
}

// Print the Queue elements
void printQueue(Queue q) {
    int i = q.front + 1;

    printf("Queue: ");

    while (i != q.rear) {
        printf("%d ", q.queue_array[i]);
        i = (i + 1) % MAX_QUEUE_SIZE;
    }

    printf("%d\n", q.queue_array[q.rear]);
}

int main() {
    Queue q;
    initializeQueue(&q);

    enqueue(&q, 10);
    enqueue(&q, 20);
    enqueue(&q, 30);
    enqueue(&q, 40);
    enqueue(&q, 50);

    printQueue(q);

    dequeue(&q);
    dequeue(&q);

    printQueue(q);

    return 0;
}