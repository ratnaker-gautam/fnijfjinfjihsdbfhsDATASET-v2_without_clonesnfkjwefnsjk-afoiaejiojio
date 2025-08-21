//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// A simple linked list to represent a queue
struct QueueNode {
    char *data;
    struct QueueNode *next;
};

struct Queue {
    struct QueueNode *head;
    struct QueueNode *tail;
};

// Create a new queue
struct Queue *createQueue() {
    struct Queue *queue = (struct Queue *)malloc(sizeof(struct Queue));
    queue->head = NULL;
    queue->tail = NULL;
    return queue;
}

// Enqueue an item to the queue
void enqueue(struct Queue *queue, char *data) {
    struct QueueNode *newNode = (struct QueueNode *)malloc(sizeof(struct QueueNode));
    newNode->data = data;
    newNode->next = NULL;

    if (queue->tail == NULL) {
        queue->head = newNode;
        queue->tail = newNode;
    } else {
        queue->tail->next = newNode;
        queue->tail = newNode;
    }
}

// Dequeue an item from the queue
char *dequeue(struct Queue *queue) {
    if (queue->head == NULL) {
        return NULL;
    }

    char *data = queue->head->data;
    struct QueueNode *oldHead = queue->head;
    queue->head = queue->head->next;
    if (queue->head == NULL) {
        queue->tail = NULL;
    }
    free(oldHead);
    return data;
}

// Check if the queue is empty
int isEmpty(struct Queue *queue) {
    return queue->head == NULL;
}

// Print the queue
void printQueue(struct Queue *queue) {
    struct QueueNode *current = queue->head;
    while (current != NULL) {
        printf("%s\n", current->data);
        current = current->next;
    }
}

// A simple smart home automation system
int main() {
    // Create a queue to store the tasks
    struct Queue *tasks = createQueue();

    // Add some tasks to the queue
    enqueue(tasks, "Turn on the lights");
    enqueue(tasks, "Set the thermostat to 70 degrees");
    enqueue(tasks, "Play some music");
    enqueue(tasks, "Lock the doors");

    // Print the tasks
    printf("Tasks:\n");
    printQueue(tasks);

    // Process the tasks
    while (!isEmpty(tasks)) {
        char *task = dequeue(tasks);
        printf("Processing task: %s\n", task);
        // Simulate processing the task
        sleep(1);
    }

    // Free the queue
    while (!isEmpty(tasks)) {
        free(dequeue(tasks));
    }
    free(tasks);

    return 0;
}