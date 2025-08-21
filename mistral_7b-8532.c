//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUEUE_SIZE 100

typedef struct QueueElement {
    void *data;
    struct QueueElement *next;
    struct QueueElement *prev;
} QueueElement;

typedef struct Queue {
    QueueElement *head;
    QueueElement *tail;
    int size;
} Queue;

Queue *queueCreate() {
    Queue *q = (Queue *)calloc(1, sizeof(Queue));
    if (q == NULL) {
        perror("Failed to allocate memory for queue");
        return NULL;
    }
    q->size = 0;
    q->head = NULL;
    q->tail = NULL;
    return q;
}

void enqueue(Queue *q, void *data) {
    QueueElement *new_element = (QueueElement *)calloc(1, sizeof(QueueElement));
    if (new_element == NULL) {
        perror("Failed to allocate memory for new queue element");
        return;
    }
    new_element->data = data;
    new_element->next = NULL;
    new_element->prev = NULL;

    if (q->size == 0) {
        q->head = new_element;
        q->tail = new_element;
    } else {
        q->tail->next = new_element;
        new_element->prev = q->tail;
        q->tail = new_element;
    }
    q->size++;
}

void *dequeue(Queue *q) {
    if (q->size == 0) {
        fprintf(stderr, "Queue is empty\n");
        return NULL;
    }

    void *data = q->head->data;
    QueueElement *to_remove = q->head;

    if (q->size == 1) {
        q->head = NULL;
        q->tail = NULL;
    } else {
        q->head = q->head->next;
        q->head->prev = NULL;
    }

    free(to_remove);
    q->size--;

    return data;
}

void printQueue(Queue *q) {
    QueueElement *current = q->head;
    while (current != NULL) {
        printf("%p: %s\n", current->data, current->data ? (char *)current->data : "NULL");
        current = current->next;
    }
}

void queueDestroy(Queue *q) {
    while (q->size > 0) {
        void *data = dequeue(q);
        free(data);
    }
    free(q);
}

int main() {
    Queue *queue = queueCreate();

    enqueue(queue, "Hello");
    enqueue(queue, "World");
    enqueue(queue, "Decentralized");
    enqueue(queue, "Queue");

    printf("Queue contents:\n");
    printQueue(queue);

    void *data;
    while ((data = dequeue(queue)) != NULL) {
        printf("Dequeued: %s\n", data ? (char *)data : "NULL");
    }

    queueDestroy(queue);

    return 0;
}