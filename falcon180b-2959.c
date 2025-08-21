//Falcon-180B DATASET v1.0 Category: Queue Implementation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct {
    int data;
    struct node* next;
} Node;

Node* front = NULL;
Node* rear = NULL;

void enqueue(int data);
int dequeue();
void display();

int main() {
    enqueue(10);
    enqueue(20);
    enqueue(30);
    enqueue(40);

    display();

    printf("\nDequeued element: %d", dequeue());
    display();

    printf("\nDequeued element: %d", dequeue());
    display();

    printf("\nDequeued element: %d", dequeue());
    display();

    printf("\nDequeued element: %d", dequeue());
    display();

    return 0;
}

void enqueue(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));

    if (newNode == NULL) {
        printf("\nQueue is full");
        return;
    }

    newNode->data = data;
    newNode->next = NULL;

    if (front == NULL && rear == NULL) {
        front = rear = newNode;
    } else {
        rear->next = newNode;
        rear = newNode;
    }
}

int dequeue() {
    if (front == NULL) {
        printf("\nQueue is empty");
        return -1;
    }

    int data = front->data;
    Node* temp = front;
    front = front->next;

    if (front == NULL) {
        rear = NULL;
    }

    free(temp);
    return data;
}

void display() {
    if (front == NULL) {
        printf("\nQueue is empty");
        return;
    }

    Node* temp = front;

    printf("\nQueue elements: ");
    while (temp!= NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}