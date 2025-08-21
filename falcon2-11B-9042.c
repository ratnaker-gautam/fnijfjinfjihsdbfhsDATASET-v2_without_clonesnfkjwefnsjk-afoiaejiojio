//Falcon2-11B DATASET v1.0 Category: Queue Implementation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct QueueNode {
    int data;
    struct QueueNode* next;
} QueueNode;

typedef struct Queue {
    QueueNode* front;
    QueueNode* rear;
} Queue;

Queue* createQueue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->front = NULL;
    queue->rear = NULL;
    return queue;
}

int isQueueEmpty(Queue* queue) {
    return queue->front == NULL;
}

int enQueue(Queue* queue, int data) {
    QueueNode* newNode = (QueueNode*)malloc(sizeof(QueueNode));
    newNode->data = data;
    newNode->next = NULL;

    if (isQueueEmpty(queue)) {
        queue->front = newNode;
        queue->rear = newNode;
    } else {
        queue->rear->next = newNode;
        queue->rear = newNode;
    }

    return 0;
}

int deQueue(Queue* queue) {
    if (isQueueEmpty(queue)) {
        printf("Queue is empty\n");
        return 1;
    }

    QueueNode* temp = queue->front;
    queue->front = queue->front->next;
    if (queue->front == NULL) {
        queue->rear = NULL;
    }

    free(temp);

    return 0;
}

int peekFront(Queue* queue) {
    if (isQueueEmpty(queue)) {
        printf("Queue is empty\n");
        return 1;
    }

    return queue->front->data;
}

int peekRear(Queue* queue) {
    if (isQueueEmpty(queue)) {
        printf("Queue is empty\n");
        return 1;
    }

    QueueNode* temp = queue->rear;
    return temp->data;
}

int size(Queue* queue) {
    int size = 0;
    QueueNode* temp = queue->front;

    while (temp!= NULL) {
        size++;
        temp = temp->next;
    }

    return size;
}

int main() {
    Queue* queue = createQueue();

    enQueue(queue, 10);
    enQueue(queue, 20);
    enQueue(queue, 30);
    enQueue(queue, 40);
    enQueue(queue, 50);

    printf("Front element: %d\n", peekFront(queue));
    printf("Rear element: %d\n", peekRear(queue));
    printf("Size of Queue: %d\n", size(queue));

    deQueue(queue);
    deQueue(queue);
    deQueue(queue);
    deQueue(queue);
    deQueue(queue);

    printf("Front element: %d\n", peekFront(queue));
    printf("Rear element: %d\n", peekRear(queue));
    printf("Size of Queue: %d\n", size(queue));

    free(queue);

    return 0;
}