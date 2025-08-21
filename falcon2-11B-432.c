//Falcon2-11B DATASET v1.0 Category: Queue Implementation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUEUE_SIZE 10

typedef struct {
    int data;
    struct queue *next;
} node;

typedef struct {
    node *front;
    node *rear;
} queue;

queue *createQueue() {
    // Function to create a new queue
    queue *q = (queue *)malloc(sizeof(queue));
    q->front = NULL;
    q->rear = NULL;
    return q;
}

void enqueue(queue *q, int data) {
    // Function to add an item to the rear of the queue
    node *n = (node *)malloc(sizeof(node));
    n->data = data;
    n->next = NULL;
    if (q->rear == NULL) {
        // If the queue is empty, make the new node the front and rear
        q->front = q->rear = n;
    } else {
        // Otherwise, make the new node the rear and point the front to it
        q->rear->next = n;
        q->rear = n;
    }
}

int dequeue(queue *q) {
    // Function to remove the item from the front of the queue
    if (q->front == NULL) {
        // If the queue is empty, return -1
        return -1;
    }
    int data = q->front->data;
    // Store the data of the front node
    node *tmp = q->front;
    // Make the front node point to the next node
    q->front = q->front->next;
    // Free the memory of the front node
    free(tmp);
    return data;
}

int main() {
    // Create a new queue
    queue *q = createQueue();
    // Add some items to the queue
    enqueue(q, 1);
    enqueue(q, 2);
    enqueue(q, 3);
    // Print the front item of the queue
    printf("Front: %d\n", dequeue(q));
    // Print the rear item of the queue
    printf("Rear: %d\n", dequeue(q));
    // Print the front item of the queue
    printf("Front: %d\n", dequeue(q));
    // Print the rear item of the queue
    printf("Rear: %d\n", dequeue(q));
    // Print the front item of the queue
    printf("Front: %d\n", dequeue(q));
    // Print the rear item of the queue
    printf("Rear: %d\n", dequeue(q));
    return 0;
}