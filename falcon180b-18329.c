//Falcon-180B DATASET v1.0 Category: Queue Implementation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

struct Node {
    int data;
    struct Node* next;
};

struct Queue {
    struct Node* front;
    struct Node* rear;
};

void initQueue(struct Queue *q);
int isEmpty(struct Queue *q);
int isFull(struct Queue *q);
void enqueue(struct Queue *q, int data);
int dequeue(struct Queue *q);

int main() {
    struct Queue q;
    initQueue(&q);
    int choice = 0;
    while (1) {
        printf("\n");
        printf("1. Enqueue\n");
        printf("2. Dequeue\n");
        printf("3. Display\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                int data;
                printf("Enter the data to be enqueued: ");
                scanf("%d", &data);
                enqueue(&q, data);
                break;
            case 2:
                data = dequeue(&q);
                if (data == -1)
                    printf("Queue is empty\n");
                else
                    printf("Dequeued data: %d\n", data);
                break;
            case 3:
                if (isEmpty(&q))
                    printf("Queue is empty\n");
                else {
                    printf("Queue data:\n");
                    while (q.front!= NULL) {
                        printf("%d ", q.front->data);
                        q.front = q.front->next;
                    }
                    printf("\n");
                }
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}

void initQueue(struct Queue *q) {
    q->front = q->rear = NULL;
}

int isEmpty(struct Queue *q) {
    return (q->front == NULL);
}

int isFull(struct Queue *q) {
    struct Node *temp = q->rear;
    while (temp!= NULL) {
        if (temp->data == MAX_SIZE - 1)
            return 1;
        temp = temp->next;
    }
    return 0;
}

void enqueue(struct Queue *q, int data) {
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory error\n");
        return;
    }
    newNode->data = data;
    newNode->next = NULL;
    if (isEmpty(q)) {
        q->front = newNode;
        q->rear = newNode;
    }
    else {
        q->rear->next = newNode;
        q->rear = newNode;
    }
}

int dequeue(struct Queue *q) {
    int data;
    if (isEmpty(q))
        return -1;
    data = q->front->data;
    struct Node *temp = q->front;
    q->front = q->front->next;
    if (q->front == NULL)
        q->rear = NULL;
    free(temp);
    return data;
}