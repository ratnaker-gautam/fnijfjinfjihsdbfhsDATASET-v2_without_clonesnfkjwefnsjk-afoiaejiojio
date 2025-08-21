//GEMINI-pro DATASET v1.0 Category: Queue Implementation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// A node in the queue
struct Node {
    int data;
    struct Node *next;
};

// The queue itself is a linked list
struct Queue {
    struct Node *head;
    struct Node *tail;
};

// Create a new queue
struct Queue *createQueue() {
    struct Queue *queue = (struct Queue *)malloc(sizeof(struct Queue));
    if (queue == NULL) {
        return NULL;
    }
    queue->head = NULL;
    queue->tail = NULL;
    return queue;
}

// Enqueue an element into the queue
bool enqueue(struct Queue *queue, int data) {
    struct Node *node = (struct Node *)malloc(sizeof(struct Node));
    if (node == NULL) {
        return false;
    }
    node->data = data;
    node->next = NULL;
    if (queue->head == NULL) {
        queue->head = node;
        queue->tail = node;
    } else {
        queue->tail->next = node;
        queue->tail = node;
    }
    return true;
}

// Dequeue an element from the queue
bool dequeue(struct Queue *queue, int *data) {
    if (queue->head == NULL) {
        return false;
    }
    struct Node *node = queue->head;
    *data = node->data;
    queue->head = node->next;
    if (queue->head == NULL) {
        queue->tail = NULL;
    }
    free(node);
    return true;
}

// Peek at the front element of the queue
bool peek(struct Queue *queue, int *data) {
    if (queue->head == NULL) {
        return false;
    }
    *data = queue->head->data;
    return true;
}

// Check if the queue is empty
bool isEmpty(struct Queue *queue) {
    return (queue->head == NULL);
}

// Print the queue
void printQueue(struct Queue *queue) {
    struct Node *node = queue->head;
    while (node != NULL) {
        printf("%d ", node->data);
        node = node->next;
    }
    printf("\n");
}

// Destroy the queue
void destroyQueue(struct Queue *queue) {
    while (queue->head != NULL) {
        struct Node *node = queue->head;
        queue->head = node->next;
        free(node);
    }
    free(queue);
}

int main() {
    struct Queue *queue = createQueue();
    if (queue == NULL) {
        return EXIT_FAILURE;
    }

    // Enqueue some elements
    enqueue(queue, 1);
    enqueue(queue, 2);
    enqueue(queue, 3);
    enqueue(queue, 4);

    // Print the queue
    printf("Queue: ");
    printQueue(queue);

    // Dequeue some elements
    int data;
    dequeue(queue, &data);
    printf("Dequeued: %d\n", data);
    dequeue(queue, &data);
    printf("Dequeued: %d\n", data);

    // Print the queue again
    printf("Queue: ");
    printQueue(queue);

    // Peek at the front element
    int front;
    peek(queue, &front);
    printf("Front: %d\n", front);

    // Destroy the queue
    destroyQueue(queue);

    return EXIT_SUCCESS;
}