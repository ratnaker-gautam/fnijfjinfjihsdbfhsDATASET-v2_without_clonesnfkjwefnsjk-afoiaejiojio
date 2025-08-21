//GEMINI-pro DATASET v1.0 Category: Queue Implementation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

// A bright and cheerful queue implementation!

// A queue node
typedef struct queue_node {
    int data;
    struct queue_node *next;
} queue_node;

// The queue
typedef struct queue {
    queue_node *head;
    queue_node *tail;
    int size;
} queue;

// Create a new queue
queue *queue_create() {
    queue *q = malloc(sizeof(queue));
    if (!q) {
        return NULL;
    }
    q->head = NULL;
    q->tail = NULL;
    q->size = 0;
    return q;
}

// Destroy a queue
void queue_destroy(queue *q) {
    if (!q) {
        return;
    }
    while (q->head) {
        queue_node *node = q->head;
        q->head = q->head->next;
        free(node);
    }
    free(q);
}

// Enqueue an element
void queue_enqueue(queue *q, int data) {
    if (!q) {
        return;
    }
    queue_node *node = malloc(sizeof(queue_node));
    if (!node) {
        return;
    }
    node->data = data;
    node->next = NULL;
    if (!q->head) {
        q->head = node;
        q->tail = node;
    } else {
        q->tail->next = node;
        q->tail = node;
    }
    q->size++;
}

// Dequeue an element
int queue_dequeue(queue *q) {
    if (!q || !q->head) {
        return -1;
    }
    queue_node *node = q->head;
    int data = node->data;
    q->head = q->head->next;
    if (!q->head) {
        q->tail = NULL;
    }
    q->size--;
    free(node);
    return data;
}

// Get the size of the queue
int queue_size(queue *q) {
    if (!q) {
        return -1;
    }
    return q->size;
}

// Print the queue
void queue_print(queue *q) {
    if (!q) {
        return;
    }
    printf("Queue: ");
    queue_node *node = q->head;
    while (node) {
        printf("%d ", node->data);
        node = node->next;
    }
    printf("\n");
}

int main() {
    // Create a queue
    queue *q = queue_create();

    // Enqueue some elements
    queue_enqueue(q, 1);
    queue_enqueue(q, 2);
    queue_enqueue(q, 3);
    queue_enqueue(q, 4);
    queue_enqueue(q, 5);

    // Print the queue
    queue_print(q);

    // Dequeue some elements
    int data = queue_dequeue(q);
    printf("Dequeued: %d\n", data);
    data = queue_dequeue(q);
    printf("Dequeued: %d\n", data);

    // Get the size of the queue
    int size = queue_size(q);
    printf("Size: %d\n", size);

    // Destroy the queue
    queue_destroy(q);

    return 0;
}