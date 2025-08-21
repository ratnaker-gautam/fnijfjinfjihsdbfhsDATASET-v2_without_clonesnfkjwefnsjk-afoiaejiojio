//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: satisfied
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
    int size;
} Queue;

void enqueue(Queue* q, int data);
int dequeue(Queue* q);
void printQueue(Queue* q);

Queue* createQueue(int size) {
    Queue* q = (Queue*) malloc(sizeof(Queue));
    q->front = NULL;
    q->rear = NULL;
    q->size = size;
    return q;
}

void enqueue(Queue* q, int data) {
    if (q->rear == NULL) {
        q->rear = (QueueNode*) malloc(sizeof(QueueNode));
        q->rear->data = data;
        q->rear->next = NULL;
        q->front = q->rear;
    } else {
        QueueNode* newNode = (QueueNode*) malloc(sizeof(QueueNode));
        newNode->data = data;
        newNode->next = NULL;
        q->rear->next = newNode;
        q->rear = newNode;
    }

    if (q->size == q->size + 1) {
        printf("Queue is full!\n");
    }
}

int dequeue(Queue* q) {
    if (q->front == NULL) {
        printf("Queue is empty!\n");
        return -1;
    }

    int data = q->front->data;
    QueueNode* temp = q->front;
    q->front = q->front->next;

    if (q->front == NULL) {
        q->rear = NULL;
    }

    free(temp);

    return data;
}

void printQueue(Queue* q) {
    if (q->front == NULL) {
        printf("Queue is empty!\n");
        return;
    }

    QueueNode* current = q->front;

    printf("Queue: ");

    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }

    printf("\n");
}

int main() {
    Queue* queue = createQueue(5);

    enqueue(queue, 10);
    enqueue(queue, 20);
    enqueue(queue, 30);
    enqueue(queue, 40);
    enqueue(queue, 50);

    printQueue(queue);

    dequeue(queue);
    dequeue(queue);

    printQueue(queue);

    enqueue(queue, 60);

    printQueue(queue);

    return 0;
}