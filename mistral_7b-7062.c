//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: modular
#ifndef CQUEUE_H
#define CQUEUE_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_QUEUE_SIZE 100

typedef struct node {
    int data;
    struct node* next;
} Node;

typedef struct queue {
    Node* front;
    Node* rear;
    int size;
} Queue;

Queue* createQueue() {
    Queue* q = (Queue*) malloc(sizeof(Queue));
    q->front = NULL;
    q->rear = NULL;
    q->size = 0;
    return q;
}

bool isFull(Queue* q) {
    return (q->size == MAX_QUEUE_SIZE);
}

bool isEmpty(Queue* q) {
    return (q->size == 0 && q->front == NULL && q->rear == NULL);
}

void enqueue(Queue* q, int data) {
    if (isFull(q)) {
        printf("Queue is Full. Cannot Enqueue.\n");
        return;
    }

    Node* newNode = (Node*) malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (isEmpty(q)) {
        q->front = q->rear = newNode;
    } else {
        q->rear->next = newNode;
        q->rear = newNode;
    }

    q->size++;
}

int dequeue(Queue* q) {
    if (isEmpty(q)) {
        printf("Queue is Empty. Cannot Dequeue.\n");
        return -1;
    }

    int data = q->front->data;
    Node* temp = q->front;

    q->front = q->front->next;

    if (q->front == NULL) {
        q->rear = NULL;
    }

    free(temp);
    q->size--;

    return data;
}

void printQueue(Queue* q) {
    if (isEmpty(q)) {
        printf("Queue is Empty.\n");
        return;
    }

    Node* current = q->front;
    printf("Queue: ");

    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }

    printf("\n");
}

void freeQueue(Queue* q) {
    Node* current = q->front;
    Node* next;

    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }

    free(q);
}

#endif /* CQUEUE_H */

int main() {
    Queue* q = createQueue();

    enqueue(q, 10);
    enqueue(q, 20);
    enqueue(q, 30);
    enqueue(q, 40);
    enqueue(q, 50);

    printQueue(q);

    int data = dequeue(q);
    printf("Dequeued: %d\n", data);

    printQueue(q);

    data = dequeue(q);
    printf("Dequeued: %d\n", data);

    printQueue(q);

    freeQueue(q);

    return 0;
}