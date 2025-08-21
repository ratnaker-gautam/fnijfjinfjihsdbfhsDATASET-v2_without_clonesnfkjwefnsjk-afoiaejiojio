//Falcon-180B DATASET v1.0 Category: Queue Implementation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct {
    int data;
    int next;
} Node;

Node* queue[MAX_SIZE];
int front = -1;
int rear = -1;

void init() {
    int i;
    for (i = 0; i < MAX_SIZE; i++) {
        queue[i] = NULL;
    }
    front = -1;
    rear = -1;
}

void enqueue(int value) {
    Node* newNode = (Node*) malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Error: Out of memory\n");
        return;
    }
    newNode->data = value;
    newNode->next = NULL;
    if (rear == -1) {
        front = 0;
        rear = 0;
    } else {
        rear++;
    }
    queue[rear] = newNode;
}

void dequeue() {
    if (front == -1 || front > rear) {
        printf("Error: Queue is empty\n");
        return;
    }
    Node* temp = queue[front];
    queue[front] = NULL;
    front++;
    free(temp);
}

void display() {
    if (front == -1 || front > rear) {
        printf("Queue is empty\n");
        return;
    }
    Node* temp = queue[front];
    printf("Queue elements are: ");
    while (temp!= NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    int choice, value;
    init();
    do {
        printf("Enter your choice:\n");
        printf("1. Enqueue\n");
        printf("2. Dequeue\n");
        printf("3. Display\n");
        printf("4. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter the value to be enqueued: ");
                scanf("%d", &value);
                enqueue(value);
                break;
            case 2:
                dequeue();
                break;
            case 3:
                display();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    } while (1);
    return 0;
}