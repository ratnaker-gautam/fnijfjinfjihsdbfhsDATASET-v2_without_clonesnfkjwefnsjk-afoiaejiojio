//Code Llama-13B DATASET v1.0 Category: Queue Implementation ; Style: satisfied
// Unique C Queue Implementation Example Program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct for queue node
typedef struct queue_node {
    char *data;
    struct queue_node *next;
} QueueNode;

// Struct for queue
typedef struct queue {
    QueueNode *front;
    QueueNode *rear;
} Queue;

// Function to create a new queue
Queue *create_queue() {
    Queue *q = (Queue *)malloc(sizeof(Queue));
    q->front = NULL;
    q->rear = NULL;
    return q;
}

// Function to enqueue an element in the queue
void enqueue(Queue *q, char *data) {
    QueueNode *new_node = (QueueNode *)malloc(sizeof(QueueNode));
    new_node->data = data;
    new_node->next = NULL;
    if (q->front == NULL) {
        q->front = new_node;
        q->rear = new_node;
    } else {
        q->rear->next = new_node;
        q->rear = new_node;
    }
}

// Function to dequeue an element from the queue
char *dequeue(Queue *q) {
    if (q->front == NULL) {
        return NULL;
    }
    QueueNode *temp = q->front;
    char *data = temp->data;
    q->front = temp->next;
    free(temp);
    return data;
}

// Function to check if the queue is empty
int is_empty(Queue *q) {
    return q->front == NULL;
}

int main() {
    Queue *q = create_queue();
    enqueue(q, "First");
    enqueue(q, "Second");
    enqueue(q, "Third");
    char *data = dequeue(q);
    printf("Dequeued data: %s\n", data);
    data = dequeue(q);
    printf("Dequeued data: %s\n", data);
    data = dequeue(q);
    printf("Dequeued data: %s\n", data);
    data = dequeue(q);
    printf("Dequeued data: %s\n", data);
    return 0;
}