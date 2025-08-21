//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUEUE_SIZE 10

typedef struct queue {
    int items[MAX_QUEUE_SIZE];
    int front;
    int rear;
} Queue;

void initQueue(Queue *q) {
    q->front = 0;
    q->rear = -1;
}

int isFull(Queue *q) {
    return (q->rear + 1) % MAX_QUEUE_SIZE == q->front;
}

int isEmpty(Queue *q) {
    return q->rear == q->front;
}

void enqueue(Queue *q, int item) {
    if (isFull(q)) {
        fprintf(stderr, "Queue is full, cannot enqueue %d\n", item);
        return;
    }
    q->items[++(q->rear) % MAX_QUEUE_SIZE] = item;
}

int dequeue(Queue *q) {
    if (isEmpty(q)) {
        fprintf(stderr, "Queue is empty, cannot dequeue\n");
        return -1;
    }
    int item = q->items[q->front++];
    if (q->front > q->rear) {
        q->front = q->rear;
    }
    return item;
}

void printQueue(Queue q) {
    if (isEmpty(&q)) {
        printf("Queue is empty\n");
        return;
    }

    printf("Queue: [");
    for (int i = q.front; i != q.rear; i = (i + 1) % MAX_QUEUE_SIZE) {
        printf("%d, ", q.items[i]);
    }
    printf("%d]\n", q.items[q.rear]);
}

void createRandomQueue(Queue *q) {
    srand(time(NULL));
    for (int i = 0; i < 5; i++) {
        enqueue(q, rand() % 10);
    }
}

int main(void) {
    Queue q;
    initQueue(&q);

    printf("Initial Queue: \n");
    printQueue(q);

    createRandomQueue(&q);

    printf("Random Queue: \n");
    printQueue(q);

    printf("Dequeue: %d\n", dequeue(&q));
    printf("Dequeue: %d\n", dequeue(&q));

    printf("Queue after dequeueing twice: \n");
    printQueue(q);

    return EXIT_SUCCESS;
}