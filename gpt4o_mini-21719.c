//GPT-4o-mini DATASET v1.0 Category: Queue Implementation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define QUEUE_SIZE 10  // Bound the queue size for simplicity
#define DATA_SIZE 256  // Size of the data to be held in the queue

typedef struct Queue {
    char **items;       // Array of pointers to store queue items
    int front;         // Index of the front of the queue
    int rear;          // Index of the rear of the queue
    int count;         // Number of items in the queue
} Queue;

// Function prototypes
Queue* createQueue();
void destroyQueue(Queue *q);
int isFull(Queue *q);
int isEmpty(Queue *q);
int enqueue(Queue *q, const char *item);
int dequeue(Queue *q, char *buffer);
void clearQueue(Queue *q);

int main() {
    Queue *q = createQueue();
    if (q == NULL) {
        fprintf(stderr, "Failed to create the queue. Exiting...\n");
        return EXIT_FAILURE;
    }

    char buffer[DATA_SIZE];

    // Enqueue items into the queue
    for (int i = 0; i < 15; i++) {
        char item[DATA_SIZE];
        snprintf(item, DATA_SIZE, "Item %d", i);
        if (enqueue(q, item) == -1) {
            fprintf(stderr, "Failed to enqueue '%s': Queue might be full or an unexpected error occurred.\n", item);
        }
    }

    // Dequeue items from the queue
    for (int i = 0; i < 15; i++) {
        if (dequeue(q, buffer) == -1) {
            fprintf(stderr, "Failed to dequeue: Queue might be empty or an unexpected error occurred.\n");
        } else {
            printf("Dequeued: %s\n", buffer);
        }
    }

    destroyQueue(q);
    return EXIT_SUCCESS;
}

Queue* createQueue() {
    Queue *q = (Queue *)malloc(sizeof(Queue));
    if (q == NULL) {
        fprintf(stderr, "Memory allocation failed for Queue structure.\n");
        return NULL;
    }
    
    q->items = (char **)malloc(QUEUE_SIZE * sizeof(char *));
    if (q->items == NULL) {
        fprintf(stderr, "Memory allocation failed for Queue items.\n");
        free(q);
        return NULL;
    }
    
    for (int i = 0; i < QUEUE_SIZE; i++) {
        q->items[i] = NULL; // Initialize pointers to NULL
    }

    q->front = 0;
    q->rear = -1;
    q->count = 0;
    return q;
}

void destroyQueue(Queue *q) {
    if (q == NULL) {
        fprintf(stderr, "Attempted to destroy a NULL queue. Exiting cleanup.\n");
        return;
    }
    clearQueue(q);
    free(q->items);
    free(q);
    fprintf(stdout, "Queue destroyed successfully.\n");
}

int isFull(Queue *q) {
    if (q == NULL) {
        fprintf(stderr, "Checked if a NULL queue is full. Exiting...\n");
        exit(EXIT_FAILURE);
    }
    return q->count == QUEUE_SIZE;
}

int isEmpty(Queue *q) {
    if (q == NULL) {
        fprintf(stderr, "Checked if a NULL queue is empty. Exiting...\n");
        exit(EXIT_FAILURE);
    }
    return q->count == 0;
}

int enqueue(Queue *q, const char *item) {
    if (q == NULL || item == NULL) {
        fprintf(stderr, "Invalid input to enqueue function. Queue or item is NULL.\n");
        return -1;
    }
    
    if (isFull(q)) {
        fprintf(stderr, "Queue is full! Enqueue operation failed for '%s'.\n", item);
        return -1; // Queue is full
    }

    q->rear = (q->rear + 1) % QUEUE_SIZE; // Circular movement
    q->items[q->rear] = strdup(item); // Allocate copy of string
    if (q->items[q->rear] == NULL) {
        fprintf(stderr, "Memory allocation failed for item in the queue.\n");
        return -1; // Allocation failed
    }
    
    q->count++;
    return 0; // Success
}

int dequeue(Queue *q, char *buffer) {
    if (q == NULL || buffer == NULL) {
        fprintf(stderr, "Invalid input to dequeue function. Queue or buffer is NULL.\n");
        return -1;
    }
    
    if (isEmpty(q)) {
        fprintf(stderr, "Queue is empty! Dequeue operation could not be performed.\n");
        return -1; // Queue is empty
    }

    strcpy(buffer, q->items[q->front]); // Copy item to buffer
    free(q->items[q->front]); // Free the memory allocated for the dequeued item
    q->items[q->front] = NULL; // Avoid dangling pointer
    q->front = (q->front + 1) % QUEUE_SIZE; // Circular movement
    q->count--;
    return 0; // Success
}

void clearQueue(Queue *q) {
    if (q == NULL) {
        fprintf(stderr, "Attempted to clear a NULL queue. Exiting...\n");
        return;
    }
    while (!isEmpty(q)) {
        char temp[DATA_SIZE];
        dequeue(q, temp); // Keep dequeueing until the queue is empty
    }
    fprintf(stdout, "Queue cleared successfully.\n");
}