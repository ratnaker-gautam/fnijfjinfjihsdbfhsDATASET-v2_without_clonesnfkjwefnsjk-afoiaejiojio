//Gemma-7B DATASET v1.0 Category: Queue Implementation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 5

typedef struct Node {
    char data;
    struct Node* next;
} Node;

typedef struct Queue {
    Node* head;
    Node* tail;
    int size;
} Queue;

void enqueue(Queue* queue, char data) {
    Node* newNode = malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (queue->head == NULL) {
        queue->head = newNode;
        queue->tail = newNode;
    } else {
        queue->tail->next = newNode;
        queue->tail = newNode;
    }

    queue->size++;
}

char dequeue(Queue* queue) {
    if (queue->head == NULL) {
        return -1;
    }

    Node* oldHead = queue->head;
    queue->head = oldHead->next;

    queue->size--;

    return oldHead->data;
}

int main() {
    Queue* queue = malloc(sizeof(Queue));
    queue->head = NULL;
    queue->tail = NULL;
    queue->size = 0;

    enqueue(queue, 'a');
    enqueue(queue, 'b');
    enqueue(queue, 'c');
    enqueue(queue, 'd');

    char data = dequeue(queue);
    printf("%c", data);

    data = dequeue(queue);
    printf("%c", data);

    data = dequeue(queue);
    printf("%c", data);

    data = dequeue(queue);
    printf("%c", data);

    return 0;
}