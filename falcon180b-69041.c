//Falcon-180B DATASET v1.0 Category: Queue Implementation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100
#define TRUE 1
#define FALSE 0

// Define a node structure
typedef struct node {
    int data;
    struct node* next;
} Node;

// Define the queue structure
typedef struct queue {
    Node* front;
    Node* rear;
    int size;
} Queue;

// Function to create a new node
Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// Function to create an empty queue
Queue* createQueue() {
    Queue* newQueue = (Queue*)malloc(sizeof(Queue));
    newQueue->front = NULL;
    newQueue->rear = NULL;
    newQueue->size = 0;
    return newQueue;
}

// Function to check if the queue is empty
int isEmpty(Queue* queue) {
    if (queue->front == NULL && queue->rear == NULL) {
        return TRUE;
    } else {
        return FALSE;
    }
}

// Function to check if the queue is full
int isFull(Queue* queue) {
    if (queue->size >= MAX_SIZE) {
        return TRUE;
    } else {
        return FALSE;
    }
}

// Function to enqueue an element
void enqueue(Queue* queue, int data) {
    Node* newNode = createNode(data);
    if (isEmpty(queue)) {
        queue->front = newNode;
        queue->rear = newNode;
    } else {
        queue->rear->next = newNode;
        queue->rear = newNode;
    }
    queue->size++;
}

// Function to dequeue an element
int dequeue(Queue* queue) {
    int data = -1;
    if (!isEmpty(queue)) {
        Node* temp = queue->front;
        data = temp->data;
        queue->front = queue->front->next;
        free(temp);
        queue->size--;
    }
    return data;
}

// Function to display the queue
void display(Queue* queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty.\n");
    } else {
        printf("Queue: ");
        Node* temp = queue->front;
        while (temp!= NULL) {
            printf("%d ", temp->data);
            temp = temp->next;
        }
        printf("\n");
    }
}

int main() {
    Queue* myQueue = createQueue();
    enqueue(myQueue, 5);
    enqueue(myQueue, 10);
    enqueue(myQueue, 15);
    display(myQueue);
    dequeue(myQueue);
    dequeue(myQueue);
    display(myQueue);
    dequeue(myQueue);
    display(myQueue);
    enqueue(myQueue, 20);
    display(myQueue);
    return 0;
}