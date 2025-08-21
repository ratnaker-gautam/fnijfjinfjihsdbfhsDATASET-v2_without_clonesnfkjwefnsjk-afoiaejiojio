//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_QUEUE_SIZE 10

typedef struct {
    char messages[MAX_QUEUE_SIZE][50];
    int head;
    int tail;
    int size;
} Queue;

void initQueue(Queue *queue) {
    queue->head = 0;
    queue->tail = 0;
    queue->size = 0;
}

bool isQueueFull(Queue *queue) {
    return (queue->size == MAX_QUEUE_SIZE);
}

bool isQueueEmpty(Queue *queue) {
    return (queue->size == 0);
}

void addMessage(Queue *queue, char *message) {
    if (isQueueFull(queue)) {
        printf("Queue is full!\n");
        return;
    }
    strcpy(queue->messages[queue->tail], message);
    queue->tail = (queue->tail + 1) % MAX_QUEUE_SIZE;
    queue->size++;
}

char *removeMessage(Queue *queue) {
    if (isQueueEmpty(queue)) {
        printf("Queue is empty!\n");
        return NULL;
    }
    char *message = queue->messages[queue->head];
    queue->head = (queue->head + 1) % MAX_QUEUE_SIZE;
    queue->size--;
    return message;
}

void displayQueue(Queue queue) {
    if (isQueueEmpty(&queue)) {
        printf("Queue is empty.\n");
        return;
    }

    printf("Queue size: %d\n", queue.size);
    printf("Queue messages:\n");

    for (int i = queue.head; i != queue.tail; i = (i + 1) % MAX_QUEUE_SIZE) {
        printf("- %s\n", queue.messages[i]);
    }
}

int main() {
    Queue queue;
    initQueue(&queue);

    char message[50];

    addMessage(&queue, "Message from group A: We have water!");
    addMessage(&queue, "Message from group B: Danger! Raider alert!");
    addMessage(&queue, "Message from group C: Medkit found!");

    displayQueue(queue);

    printf("\nRemoved message: %s\n", removeMessage(&queue));
    displayQueue(queue);

    printf("\nAdding message: We have found a safe shelter!\n");
    addMessage(&queue, "We have found a safe shelter!");
    displayQueue(queue);

    return 0;
}