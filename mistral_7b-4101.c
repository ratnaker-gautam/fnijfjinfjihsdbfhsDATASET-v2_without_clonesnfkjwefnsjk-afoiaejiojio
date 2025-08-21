//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_QUEUE_SIZE 10

typedef struct queue {
    int front;
    int rear;
    int size;
    int capacity;
    void* data;
} Queue;

Queue* createQueue() {
    Queue* queue = (Queue*) malloc(sizeof(Queue));
    if (queue == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    queue->data = malloc(MAX_QUEUE_SIZE * sizeof(void*));
    if (queue->data == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        free(queue);
        exit(EXIT_FAILURE);
    }
    queue->front = queue->size = queue->capacity = 0;
    queue->rear = -1;
    return queue;
}

bool isQueueFull(Queue* queue) {
    return (queue->size == queue->capacity);
}

bool isQueueEmpty(Queue* queue) {
    return (queue->size == 0);
}

void enqueue(Queue* queue, void* data, size_t size) {
    if (isQueueFull(queue)) {
        fprintf(stderr, "Queue is full. Cannot enqueue.\n");
        return;
    }
    void* temp_data = queue->data + (queue->rear + 1) * sizeof(void*);
    memcpy(temp_data, data, size);
    queue->rear = (queue->rear + 1) % queue->capacity;
    queue->size++;
}

void* dequeue(Queue* queue) {
    if (isQueueEmpty(queue)) {
        fprintf(stderr, "Queue is empty. Cannot dequeue.\n");
        return NULL;
    }
    void* data = queue->data + queue->front * sizeof(void*);
    queue->front = (queue->front + 1) % queue->capacity;
    queue->size--;
    return data;
}

void printQueue(Queue* queue) {
    if (isQueueEmpty(queue)) {
        printf("Queue is empty.\n");
        return;
    }
    printf("Queue: [");
    for (int i = queue->front; i != queue->rear; i = (i + 1) % queue->capacity) {
        void* data = queue->data + i * sizeof(void*);
        printf("%s ", (char*) data);
    }
    printf("%s]\n", (char*) queue->data + queue->rear * sizeof(void*));
}

int main() {
    Queue* queue = createQueue();

    enqueue(queue, "Hello", sizeof("Hello") + 1);
    enqueue(queue, "World", sizeof("World") + 1);
    enqueue(queue, "!", sizeof("!"));

    printQueue(queue);

    void* str = dequeue(queue);
    printf("Dequeued: %s\n", (char*) str);

    if (isQueueEmpty(queue)) {
        printf("Queue is empty.\n");
    } else {
        printQueue(queue);
    }

    void* str2 = "C Queue Implementation";
    enqueue(queue, str2, sizeof(str2) + 1);
    printQueue(queue);

    free(queue->data);
    free(queue);

    return 0;
}