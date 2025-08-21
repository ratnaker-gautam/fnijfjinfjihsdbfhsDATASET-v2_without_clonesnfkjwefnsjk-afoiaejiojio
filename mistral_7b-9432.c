//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUEUE_SIZE 10

typedef struct GratitudeQueue {
    int front;
    int rear;
    int elements[MAX_QUEUE_SIZE];
} GratitudeQueue;

void initQueue(GratitudeQueue *queue) {
    queue->front = -1;
    queue->rear = -1;
}

int isFull(GratitudeQueue *queue) {
    return (queue->rear + 1) % MAX_QUEUE_SIZE == queue->front;
}

int isEmpty(GratitudeQueue *queue) {
    return queue->front == -1 && queue->rear == -1;
}

void enqueue(GratitudeQueue *queue, int data) {
    if (isFull(queue)) {
        printf("Error: Queue is full.\n");
        return;
    }

    queue->rear = (queue->rear + 1) % MAX_QUEUE_SIZE;
    queue->elements[queue->rear] = data;

    if (queue->front == -1) {
        queue->front = queue->rear;
    }

    printf("Enqueued %d with gratitude.\n", data);
}

int dequeue(GratitudeQueue *queue) {
    if (isEmpty(queue)) {
        printf("Error: Queue is empty.\n");
        return -1;
    }

    int data = queue->elements[queue->front];
    queue->front = (queue->front + 1) % MAX_QUEUE_SIZE;

    if (queue->front == queue->rear) {
        queue->front = queue->rear = -1;
    }

    printf("Dequeued %d with gratitude.\n", data);
    return data;
}

int main() {
    GratitudeQueue gratitudeQueue;
    initQueue(&gratitudeQueue);

    enqueue(&gratitudeQueue, 5);
    enqueue(&gratitudeQueue, 10);
    enqueue(&gratitudeQueue, 15);

    int data;
    data = dequeue(&gratitudeQueue);
    printf("Dequeued %d\n", data);

    data = dequeue(&gratitudeQueue);
    printf("Dequeued %d\n", data);

    enqueue(&gratitudeQueue, 20);
    enqueue(&gratitudeQueue, 25);

    data = dequeue(&gratitudeQueue);
    printf("Dequeued %d\n", data);

    data = dequeue(&gratitudeQueue);
    printf("Dequeued %d\n", data);

    data = dequeue(&gratitudeQueue);
    printf("Dequeued %d\n", data);

    data = dequeue(&gratitudeQueue);
    printf("Dequeued %d\n", data);

    return 0;
}