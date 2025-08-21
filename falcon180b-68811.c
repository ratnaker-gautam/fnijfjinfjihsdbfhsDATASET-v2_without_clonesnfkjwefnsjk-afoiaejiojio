//Falcon-180B DATASET v1.0 Category: Queue Implementation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct Queue {
    Node *front;
    Node *rear;
    int size;
} Queue;

Queue *createQueue() {
    Queue *q = (Queue *) malloc(sizeof(Queue));
    q->front = NULL;
    q->rear = NULL;
    q->size = 0;
    return q;
}

void enqueue(Queue *q, int data) {
    Node *newNode = (Node *) malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    if (q->rear == NULL) {
        q->front = newNode;
        q->rear = newNode;
    } else {
        q->rear->next = newNode;
        q->rear = newNode;
    }
    q->size++;
}

int dequeue(Queue *q) {
    int data = -1;
    if (q->front == NULL) {
        printf("Queue is empty\n");
        return data;
    }
    Node *temp = q->front;
    data = temp->data;
    q->front = q->front->next;
    free(temp);
    q->size--;
    return data;
}

int isEmpty(Queue *q) {
    if (q->front == NULL) {
        return 1;
    } else {
        return 0;
    }
}

int isFull(Queue *q) {
    if (q->size == MAX_SIZE - 1) {
        return 1;
    } else {
        return 0;
    }
}

void display(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
    } else {
        Node *temp = q->front;
        printf("Queue elements are: ");
        while (temp!= NULL) {
            printf("%d ", temp->data);
            temp = temp->next;
        }
        printf("\n");
    }
}

int main() {
    Queue *q = createQueue();
    enqueue(q, 1);
    enqueue(q, 2);
    enqueue(q, 3);
    enqueue(q, 4);
    enqueue(q, 5);
    display(q);
    printf("Dequeued element is: %d\n", dequeue(q));
    display(q);
    printf("Dequeued element is: %d\n", dequeue(q));
    display(q);
    printf("Dequeued element is: %d\n", dequeue(q));
    display(q);
    printf("Dequeued element is: %d\n", dequeue(q));
    display(q);
    printf("Dequeued element is: %d\n", dequeue(q));
    display(q);
    return 0;
}