//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#define MAX_QUEUE_SIZE 10

// Queue structure definition
typedef struct {
    int front;
    int rear;
    int queue_size;
    int items[MAX_QUEUE_SIZE];
} Queue;

void enqueue(Queue *queue, int item) {
    if (queue->rear >= MAX_QUEUE_SIZE) {
        printf("Queue is full. Cannot enqueue %d\n", item);
        return;
    }
    queue->items[queue->rear] = item;
    queue->rear++;
}

int dequeue(Queue *queue) {
    if (queue->front >= queue->rear) {
        printf("Queue is empty. Cannot dequeue\n");
        return -1;
    }
    int item = queue->items[queue->front];
    queue->front++;
    return item;
}

int queue_size(Queue *queue) {
    return queue->rear - queue->front;
}

int queue_empty(Queue *queue) {
    return queue->front >= queue->rear;
}

int main() {
    Queue my_queue = {0, 0, MAX_QUEUE_SIZE};

    printf("Peaceful Queue Implementation in C\n");
    printf("Enqueueing items: 1, 2, 3, 4, 5...\n");

    for (int i = 1; i <= 5; i++) {
        enqueue(&my_queue, i);
        printf("Enqueued %d. Current queue size: %d\n", i, queue_size(&my_queue));
    }

    printf("Dequeuing items: %d, %d, %d, %d, %d...\n",
           dequeue(&my_queue), dequeue(&my_queue), dequeue(&my_queue),
           dequeue(&my_queue), dequeue(&my_queue));

    printf("Current queue size: %d\n", queue_size(&my_queue));

    if (queue_empty(&my_queue)) {
        printf("Queue is empty\n");
    } else {
        printf("Queue is not empty\n");
    }

    return 0;
}