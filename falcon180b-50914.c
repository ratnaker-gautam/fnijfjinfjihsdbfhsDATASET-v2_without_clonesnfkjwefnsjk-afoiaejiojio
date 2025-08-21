//Falcon-180B DATASET v1.0 Category: Queue Implementation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

//node structure for queue
typedef struct node {
    void* data;
    struct node* next;
} Node;

//queue structure
typedef struct {
    Node* front;
    Node* rear;
    int size;
} Queue;

//initialize empty queue
Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->front = NULL;
    q->rear = NULL;
    q->size = 0;
    return q;
}

//check if queue is empty
bool isEmpty(Queue* q) {
    return q->front == NULL && q->rear == NULL;
}

//add element to rear of queue
void enqueue(Queue* q, void* data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    if(isEmpty(q)) {
        q->front = newNode;
        q->rear = newNode;
    }
    else {
        q->rear->next = newNode;
        q->rear = newNode;
    }
    q->size++;
}

//remove element from front of queue
void* dequeue(Queue* q) {
    if(isEmpty(q)) {
        printf("Queue is empty\n");
        return NULL;
    }
    Node* temp = q->front;
    void* data = temp->data;
    q->front = q->front->next;
    free(temp);
    q->size--;
    return data;
}

//display elements in queue
void display(Queue* q) {
    if(isEmpty(q)) {
        printf("Queue is empty\n");
        return;
    }
    Node* temp = q->front;
    printf("Queue elements: ");
    while(temp!= NULL) {
        printf("%p ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

//main function to test queue operations
int main() {
    Queue* q = createQueue();
    enqueue(q, (void*)1);
    enqueue(q, (void*)2);
    enqueue(q, (void*)3);
    display(q);
    void* data = dequeue(q);
    printf("Dequeued element: %p\n", data);
    display(q);
    dequeue(q);
    dequeue(q);
    display(q);
    return 0;
}