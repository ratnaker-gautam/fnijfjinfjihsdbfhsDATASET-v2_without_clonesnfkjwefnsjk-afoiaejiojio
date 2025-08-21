//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#define MAX_QUEUE_SIZE 10

typedef struct CircularQueue {
    int data[MAX_QUEUE_SIZE];
    int front;
    int rear;
} CircularQueue;

void InitializeQueue(CircularQueue *queue) {
    queue->front = 0;
    queue->rear = 0;
}

int IsFull(CircularQueue *queue) {
    return ((queue->rear + 1) % MAX_QUEUE_SIZE == queue->front);
}

int IsEmpty(CircularQueue *queue) {
    return (queue->front == queue->rear);
}

void Enqueue(CircularQueue *queue, int item) {
    if (IsFull(queue)) {
        printf("Error: Queue is full.\n");
        return;
    }
    queue->rear = (queue->rear + 1) % MAX_QUEUE_SIZE;
    queue->data[queue->rear] = item;
}

int Dequeue(CircularQueue *queue) {
    if (IsEmpty(queue)) {
        printf("Error: Queue is empty.\n");
        return -1;
    }
    int item = queue->data[queue->front];
    queue->front = (queue->front + 1) % MAX_QUEUE_SIZE;
    return item;
}

int main() {
    CircularQueue queue;
    InitializeQueue(&queue);

    Enqueue(&queue, 5);
    Enqueue(&queue, 10);
    Enqueue(&queue, 15);

    printf("Dequeued: %d\n", Dequeue(&queue));
    printf("Dequeued: %d\n", Dequeue(&queue));
    printf("Dequeued: %d\n", Dequeue(&queue));

    Enqueue(&queue, 20);

    printf("Queue contains:\n");
    for (int i = queue.front; i != queue.rear; i = (i + 1) % MAX_QUEUE_SIZE) {
        printf("%d ", queue.data[i]);
    }

    return 0;
}