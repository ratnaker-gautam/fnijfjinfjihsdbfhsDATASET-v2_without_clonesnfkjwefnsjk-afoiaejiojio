//GEMINI-pro DATASET v1.0 Category: Queue Implementation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct Queue {
    Node *front;
    Node *rear;
    int size;
    int max_size;
} Queue;

Queue *createQueue(int max_size) {
    Queue *queue = (Queue *)malloc(sizeof(Queue));
    if (!queue) {
        return NULL;
    }

    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
    queue->max_size = max_size;

    return queue;
}

bool isEmpty(Queue *queue) {
    return queue->size == 0;
}

bool isFull(Queue *queue) {
    return queue->size == queue->max_size;
}

void enqueue(Queue *queue, int data) {
    if (isFull(queue)) {
        printf("Queue is full. Cannot enqueue.\n");
        return;
    }

    Node *new_node = (Node *)malloc(sizeof(Node));
    if (!new_node) {
        printf("Could not allocate memory for new node.\n");
        return;
    }

    new_node->data = data;
    new_node->next = NULL;

    if (isEmpty(queue)) {
        queue->front = new_node;
        queue->rear = new_node;
    } else {
        queue->rear->next = new_node;
        queue->rear = new_node;
    }

    queue->size++;
}

int dequeue(Queue *queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty. Cannot dequeue.\n");
        return -1;
    }

    int data = queue->front->data;
    Node *temp = queue->front;

    if (queue->front == queue->rear) {
        queue->front = NULL;
        queue->rear = NULL;
    } else {
        queue->front = queue->front->next;
    }

    free(temp);
    queue->size--;

    return data;
}

int front(Queue *queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty. No front element.\n");
        return -1;
    }

    return queue->front->data;
}

int rear(Queue *queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty. No rear element.\n");
        return -1;
    }

    return queue->rear->data;
}

void printQueue(Queue *queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty.\n");
    } else {
        Node *temp = queue->front;
        while (temp) {
            printf("%d  ", temp->data);
            temp = temp->next;
        }
        printf("\n");
    }
}

void destroyQueue(Queue *queue) {
    if (queue) {
        Node *temp;
        while (queue->front) {
            temp = queue->front;
            queue->front = queue->front->next;
            free(temp);
        }
        free(queue);
    }
}

int main() {
    Queue *queue = createQueue(5);

    if (queue) {
        printf("Queue created successfully.\n");

        printf("Is queue empty? %s\n", isEmpty(queue) ? "True" : "False");

        enqueue(queue, 10);
        enqueue(queue, 20);
        enqueue(queue, 30);
        enqueue(queue, 40);
        enqueue(queue, 50);

        printf("Queue after enqueue: ");
        printQueue(queue);

        printf("Is queue empty? %s\n", isEmpty(queue) ? "True" : "False");
        printf("Is queue full? %s\n", isFull(queue) ? "True" : "False");

        printf("Front element: %d\n", front(queue));
        printf("Rear element: %d\n", rear(queue));

        int data = dequeue(queue);
        printf("Dequeued: %d\n", data);

        printf("Queue after dequeue: ");
        printQueue(queue);

        destroyQueue(queue);
        printf("Queue destroyed successfully.\n");
    } else {
        printf("Could not create queue.\n");
    }

    return 0;
}