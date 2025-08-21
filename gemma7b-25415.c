//Gemma-7B DATASET v1.0 Category: Queue Implementation ; Style: ephemeral
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define MAX_SIZE 10

typedef struct Node {
    char data;
    struct Node* next;
} Node;

struct Queue {
    Node* head;
    Node* tail;
    int size;
    int maxSize;
};

void enqueue(struct Queue* queue, char data) {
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
    if (queue->size >= queue->maxSize) {
        printf("Queue Overflow!\n");
    }
}

char dequeue(struct Queue* queue) {
    if (queue->head == NULL) {
        printf("Queue Underflow!\n");
        return '\0';
    }

    char data = queue->head->data;
    queue->head = queue->head->next;
    queue->size--;

    return data;
}

int main() {
    struct Queue* queue = malloc(sizeof(struct Queue));
    queue->maxSize = MAX_SIZE;
    queue->head = NULL;
    queue->tail = NULL;
    queue->size = 0;

    enqueue(queue, 'a');
    enqueue(queue, 'b');
    enqueue(queue, 'c');
    enqueue(queue, 'd');
    enqueue(queue, 'e');

    char data = dequeue(queue);
    printf("%c\n", data);

    data = dequeue(queue);
    printf("%c\n", data);

    data = dequeue(queue);
    printf("%c\n", data);

    return 0;
}