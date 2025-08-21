//GPT-4o-mini DATASET v1.0 Category: Queue Implementation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

#define MAX_QUEUE_SIZE 10

typedef struct {
    int elements[MAX_QUEUE_SIZE];
    int front;
    int rear;
} Queue;

void initializeQueue(Queue *q) {
    q->front = 0;
    q->rear = -1;
}

int isQueueFull(Queue *q) {
    return (q->rear + 1) % MAX_QUEUE_SIZE == q->front;
}

int isQueueEmpty(Queue *q) {
    return q->rear == q->front - 1;
}

void enqueue(Queue *q, int value) {
    if (isQueueFull(q)) {
        printf("Queue is full! Cannot enqueue %d\n", value);
        return;
    }
    q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
    q->elements[q->rear] = value;
    printf("Enqueued: %d\n", value);
}

int dequeue(Queue *q) {
    if (isQueueEmpty(q)) {
        printf("Queue is empty! Cannot dequeue.\n");
        return -1;
    }
    int value = q->elements[q->front];
    q->front = (q->front + 1) % MAX_QUEUE_SIZE;
    printf("Dequeued: %d\n", value);
    return value;
}

void displayQueue(Queue *q) {
    if (isQueueEmpty(q)) {
        printf("Queue is empty!\n");
        return;
    }
    printf("Queue elements: ");
    for (int i = 0; i < (MAX_QUEUE_SIZE + q->rear - q->front) % MAX_QUEUE_SIZE; i++) {
        printf("%d ", q->elements[(q->front + i) % MAX_QUEUE_SIZE]);
    }
    printf("\n");
}

int main() {
    Queue myQueue;
    initializeQueue(&myQueue);

    enqueue(&myQueue, 10);
    enqueue(&myQueue, 20);
    enqueue(&myQueue, 30);
    
    displayQueue(&myQueue);

    dequeue(&myQueue);
    displayQueue(&myQueue);

    enqueue(&myQueue, 40);
    enqueue(&myQueue, 50);
    enqueue(&myQueue, 60);
    enqueue(&myQueue, 70);
    
    displayQueue(&myQueue);

    dequeue(&myQueue);
    dequeue(&myQueue);
    
    displayQueue(&myQueue);

    enqueue(&myQueue, 80);
    enqueue(&myQueue, 90);
    enqueue(&myQueue, 100);
    enqueue(&myQueue, 110);
    
    displayQueue(&myQueue);
    
    enqueue(&myQueue, 120);  // This will trigger the queue full condition
    dequeue(&myQueue);
    dequeue(&myQueue);

    return 0;
}