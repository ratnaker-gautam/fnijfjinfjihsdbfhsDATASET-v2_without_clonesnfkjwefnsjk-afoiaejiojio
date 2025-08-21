//Gemma-7B DATASET v1.0 Category: Queue Implementation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 10

typedef struct Node {
    char data[MAX_SIZE];
    struct Node* next;
} Node;

struct Queue {
    Node* head;
    Node* tail;
    int size;
    int capacity;
};

void enqueue(struct Queue* queue, char data) {
    if (queue->size == queue->capacity) {
        return;
    }

    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data[0] = data;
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

char dequeue(struct Queue* queue) {
    if (queue->size == 0) {
        return -1;
    }

    char data = queue->head->data[0];

    free(queue->head);
    queue->head = queue->head->next;
    queue->size--;

    return data;
}

int main() {
    struct Queue* queue = (struct Queue*)malloc(sizeof(struct Queue));
    queue->head = NULL;
    queue->tail = NULL;
    queue->size = 0;
    queue->capacity = MAX_SIZE;

    enqueue(queue, 'a');
    enqueue(queue, 'b');
    enqueue(queue, 'c');

    char data = dequeue(queue);
    printf("%c\n", data);

    data = dequeue(queue);
    printf("%c\n", data);

    data = dequeue(queue);
    printf("%c\n", data);

    data = dequeue(queue);
    printf("%c\n", data);

    return 0;
}