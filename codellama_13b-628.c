//Code Llama-13B DATASET v1.0 Category: Queue Implementation ; Style: cheerful
/*
 * A cheerful C Queue Implementation example program
 *
 * Author: [Your Name]
 * Date: [Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

// Define a struct to represent a node in the queue
typedef struct node {
    char value;
    struct node* next;
} node_t;

// Define a struct to represent the queue
typedef struct queue {
    node_t* front;
    node_t* rear;
    int size;
} queue_t;

// Function to create a new node
node_t* new_node(char value) {
    node_t* node = (node_t*)malloc(sizeof(node_t));
    node->value = value;
    node->next = NULL;
    return node;
}

// Function to create a new queue
queue_t* new_queue() {
    queue_t* queue = (queue_t*)malloc(sizeof(queue_t));
    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
    return queue;
}

// Function to add an element to the queue
void enqueue(queue_t* queue, char value) {
    node_t* node = new_node(value);
    if (queue->rear == NULL) {
        queue->front = node;
        queue->rear = node;
    } else {
        queue->rear->next = node;
        queue->rear = node;
    }
    queue->size++;
}

// Function to remove an element from the queue
char dequeue(queue_t* queue) {
    if (queue->front == NULL) {
        printf("Queue is empty\n");
        return '\0';
    }
    char value = queue->front->value;
    node_t* node = queue->front;
    queue->front = queue->front->next;
    free(node);
    queue->size--;
    return value;
}

// Function to peek at the front element of the queue
char peek(queue_t* queue) {
    if (queue->front == NULL) {
        printf("Queue is empty\n");
        return '\0';
    }
    return queue->front->value;
}

// Function to check if the queue is empty
int is_empty(queue_t* queue) {
    return queue->front == NULL;
}

// Function to print the queue
void print_queue(queue_t* queue) {
    node_t* node = queue->front;
    while (node != NULL) {
        printf("%c ", node->value);
        node = node->next;
    }
    printf("\n");
}

int main() {
    queue_t* queue = new_queue();
    enqueue(queue, 'a');
    enqueue(queue, 'b');
    enqueue(queue, 'c');
    enqueue(queue, 'd');
    enqueue(queue, 'e');
    print_queue(queue);
    char value = dequeue(queue);
    printf("Dequeued value: %c\n", value);
    print_queue(queue);
    value = dequeue(queue);
    printf("Dequeued value: %c\n", value);
    print_queue(queue);
    value = dequeue(queue);
    printf("Dequeued value: %c\n", value);
    print_queue(queue);
    value = peek(queue);
    printf("Peeked value: %c\n", value);
    print_queue(queue);
    return 0;
}