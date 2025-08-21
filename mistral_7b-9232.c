//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUEUE_SIZE 100

typedef struct {
    int front;
    int rear;
    char elements[MAX_QUEUE_SIZE][20];
} SpaceQueue;

void enqueue(SpaceQueue *queue, char *element) {
    if (queue->rear == MAX_QUEUE_SIZE - 1) {
        printf("Error: Queue is full. Cannot enqueue %s.\n", element);
        return;
    }

    strcpy(queue->elements[queue->rear], element);
    queue->rear++;
}

char *dequeue(SpaceQueue *queue) {
    if (queue->front == queue->rear) {
        printf("Error: Queue is empty.\n");
        return NULL;
    }

    char *element = queue->elements[queue->front];
    queue->front++;

    if (queue->front > queue->rear) {
        queue->front = queue->rear;
        queue->rear = 0;
    }

    return element;
}

int isFull(SpaceQueue *queue) {
    return queue->rear == MAX_QUEUE_SIZE - 1;
}

int isEmpty(SpaceQueue *queue) {
    return queue->front == queue->rear;
}

void printQueue(SpaceQueue *queue) {
    printf("Queue: ");

    for (int i = queue->front; i != queue->rear; i = (i + 1) % MAX_QUEUE_SIZE) {
        printf("%s -> ", queue->elements[i]);
    }

    if (queue->rear != queue->front) {
        printf("%s -> ", queue->elements[queue->rear]);
    }

    printf("END\n");
}

int main() {
    SpaceQueue queue;
    queue.front = 0;
    queue.rear = 0;

    enqueue(&queue, "Apollo 11");
    enqueue(&queue, "Gagarin");
    enqueue(&queue, "Armstrong");
    enqueue(&queue, "Shepard");

    printQueue(&queue);

    char *spacecraft = dequeue(&queue);
    printf("Dequeued: %s\n", spacecraft);

    enqueue(&queue, "Titan II");
    printQueue(&queue);

    while (!isFull(&queue) && !isEmpty(&queue)) {
        char *spacecraft = dequeue(&queue);
        printf("Dequeued: %s\n", spacecraft);
    }

    return 0;
}