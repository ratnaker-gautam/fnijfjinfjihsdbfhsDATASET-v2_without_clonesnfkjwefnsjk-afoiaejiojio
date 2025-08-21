//GPT-4o-mini DATASET v1.0 Category: Queue Implementation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_QUEUE_SIZE 100

typedef struct Queue {
    int items[MAX_QUEUE_SIZE];
    int front;
    int rear;
    int count;
} Queue;

// Function to initialize the queue
void initQueue(Queue* q) {
    q->front = 0;
    q->rear = -1;
    q->count = 0;
}

// Function to check if the queue is empty
bool isEmpty(Queue* q) {
    return (q->count == 0);
}

// Function to check if the queue is full
bool isFull(Queue* q) {
    return (q->count == MAX_QUEUE_SIZE);
}

// Function to add an element to the queue
bool enqueue(Queue* q, int value) {
    if (isFull(q)) {
        printf("Queue is full. Cannot enqueue %d\n", value);
        return false;
    }
    q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
    q->items[q->rear] = value;
    q->count++;
    return true;
}

// Function to remove an element from the queue
int dequeue(Queue* q) {
    if (isEmpty(q)) {
        printf("Queue is empty. Cannot dequeue.\n");
        return -1; // Return an error value
    }
    int value = q->items[q->front];
    q->front = (q->front + 1) % MAX_QUEUE_SIZE;
    q->count--;
    return value;
}

// Function to peek at the front element of the queue
int peek(Queue* q) {
    if (isEmpty(q)) {
        printf("Queue is empty. Cannot peek.\n");
        return -1; // Return an error value
    }
    return q->items[q->front];
}

// Function to display the queue
void displayQueue(Queue* q) {
    if (isEmpty(q)) {
        printf("Queue is empty.\n");
        return;
    }
    
    printf("Queue: ");
    for (int i = 0; i < q->count; i++) {
        printf("%d ", q->items[(q->front + i) % MAX_QUEUE_SIZE]);
    }
    printf("\n");
}

// Main function to demonstrate the queue operations
int main() {
    Queue q;
    initQueue(&q);
    
    // Enqueue elements
    for (int i = 1; i <= 10; i++) {
        enqueue(&q, i);
    }
    
    displayQueue(&q);
    
    // Peek at the front element
    printf("Front element is: %d\n", peek(&q));
    
    // Dequeue elements
    for (int i = 0; i < 5; i++) {
        printf("Dequeued: %d\n", dequeue(&q));
    }
    
    displayQueue(&q);
    
    // Adding more elements
    for (int i = 11; i <= 15; i++) {
        enqueue(&q, i);
    }
    
    displayQueue(&q);
    
    // Dequeue remaining elements
    while (!isEmpty(&q)) {
        printf("Dequeued: %d\n", dequeue(&q));
    }
    
    displayQueue(&q);
    
    return 0;
}