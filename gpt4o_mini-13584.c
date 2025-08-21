//GPT-4o-mini DATASET v1.0 Category: Queue Implementation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 5 // Size of our queue, because bigger is not always better!
#define TRUE 1
#define FALSE 0

typedef struct Queue {
    int front, rear, size;
    int array[MAX_SIZE];
} Queue;

// Function to create a queue
Queue* createQueue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    if (!queue) {
        fprintf(stderr, "Queue creation failed! Maybe too much junk food? \n");
        exit(EXIT_FAILURE);
    }
    queue->size = 0; // Size starts at 0 because nobody's here yet!
    queue->front = 0; // Front index is all the way at the back (or the front, depending on perspective!)
    queue->rear = -1; // Rear is basically hiding away
    return queue;
}

// Function to check if the queue is full
int isFull(Queue* queue) {
    return (queue->size == MAX_SIZE);
}

// Function to check if the queue is empty
int isEmpty(Queue* queue) {
    return (queue->size == 0);
}

// Function to add a number to the queue
void enqueue(Queue* queue, int item) {
    if (isFull(queue)) {
        printf("Queue is full! Can't fit in another item, let alone your hopes and dreams.\n");
        return;
    }
    queue->rear = (queue->rear + 1) % MAX_SIZE; // Round-robin style queuing!
    queue->array[queue->rear] = item;
    queue->size++;
    printf("Enqueued %d. It now feels special and wanted!\n", item);
}

// Function to remove a number from the queue
int dequeue(Queue* queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty! Like my hopes of becoming an astronaut... just floating away!\n");
        return -1; // Just like my grades if I keep this up!
    }
    int item = queue->array[queue->front];
    queue->front = (queue->front + 1) % MAX_SIZE; // Keep it rotating like a disco ball!
    queue->size--;
    printf("Dequeued %d. It had a good run, but now it's time for it to face reality!\n", item);
    return item;
}

// Function to get the front item without removing it
int peek(Queue* queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty! The front has left the building!\n");
        return -1;
    }
    return queue->array[queue->front];
}

// Function to display the queue
void displayQueue(Queue* queue) {
    if (isEmpty(queue)) {
        printf("Looking for items in the queue? You might want to reconsider the life choices.\n");
        return;
    }
    printf("Queue contains: ");
    for (int i = 0; i < queue->size; i++) {
        printf("%d ", queue->array[(queue->front + i) % MAX_SIZE]);
    }
    printf("\n");
}

// Main function
int main() {
    Queue* queue = createQueue(); // Queue makes its entrance with a dramatic flair!

    // Let's do some magical enqueueing and dequeueing
    printf("Welcome to the Queue Extravaganza! Buckle up for the ride!\n");
    
    enqueue(queue, 10);
    enqueue(queue, 20);
    enqueue(queue, 30);
    enqueue(queue, 40);
    enqueue(queue, 50);
    
    // Try to enqueue one more item to see IF queue can handle it
    enqueue(queue, 60);

    displayQueue(queue);

    dequeue(queue);
    printf("And now, let's check the front: %d (even though it wishes it could hide)\n", peek(queue));
    
    dequeue(queue);
    displayQueue(queue);
    
    enqueue(queue, 60); // They live again!
    displayQueue(queue);

    dequeue(queue);
    dequeue(queue);
    dequeue(queue);
    dequeue(queue);
    
    // Above all, let's try one more dequeue!
    dequeue(queue); // Will it make it out alive?

    // Do a final bow
    free(queue);
    printf("The queue thanks you for watching this coding circus!\n");

    return 0;
}