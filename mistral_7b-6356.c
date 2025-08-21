//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define QUEUE_SIZE 10

typedef struct queue {
    int data[QUEUE_SIZE];
    int front;
    int rear;
} queue;

queue q;

void initializeQueue() {
    q.front = -1;
    q.rear = -1;
}

int isFull() {
    return (q.rear + 1) % QUEUE_SIZE == q.front;
}

int isEmpty() {
    return q.front == -1 && q.rear == -1;
}

void enqueue(int data) {
    if (isFull()) {
        printf("Queue is Full\n");
        return;
    }
    if (isEmpty()) {
        q.front = 0;
        q.rear = 0;
    } else {
        q.rear = (q.rear + 1) % QUEUE_SIZE;
    }
    q.data[q.rear] = data;
}

int dequeue() {
    if (isEmpty()) {
        printf("Queue is Empty\n");
        return -1;
    }
    int data = q.data[q.front];
    if (q.front == q.rear) {
        q.front = -1;
        q.rear = -1;
    } else {
        q.front = (q.front + 1) % QUEUE_SIZE;
    }
    return data;
}

void printQueue() {
    int i;
    if (isEmpty()) {
        printf("Queue is Empty\n");
        return;
    }
    printf("Queue: [");
    for (i = q.front; i != q.rear; i = (i + 1) % QUEUE_SIZE) {
        printf("%d, ", q.data[i]);
    }
    printf("%d]\n", q.data[q.rear]);
}

void queueOperations() {
    initializeQueue();

    enqueue(2);
    enqueue(3);
    enqueue(4);
    enqueue(5);

    printQueue();

    dequeue();

    printQueue();

    dequeue();

    printQueue();

    dequeue();

    printQueue();

    dequeue();

    printQueue();

    enqueue(6);

    printQueue();
}

int main() {
    queueOperations();

    return 0;
}