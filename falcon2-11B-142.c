//Falcon2-11B DATASET v1.0 Category: Queue Implementation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    int data;
    struct node* next;
} Node;

typedef struct queue {
    Node* head;
    Node* tail;
    int size;
} Queue;

/* Function to create a new node */
Node* create_node(int data) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    if (new_node == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    new_node->data = data;
    new_node->next = NULL;
    return new_node;
}

/* Function to create a new queue */
Queue* create_queue() {
    Queue* new_queue = (Queue*)malloc(sizeof(Queue));
    if (new_queue == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    new_queue->head = NULL;
    new_queue->tail = NULL;
    new_queue->size = 0;
    return new_queue;
}

/* Function to add an element to the queue */
void enqueue(Queue* q, int data) {
    Node* new_node = create_node(data);
    if (new_node == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }
    if (q->head == NULL) {
        q->head = new_node;
        q->tail = new_node;
    } else {
        q->tail->next = new_node;
        q->tail = new_node;
    }
    q->size++;
}

/* Function to remove an element from the queue */
int dequeue(Queue* q) {
    if (q->head == NULL) {
        printf("Queue is empty!\n");
        return -1;
    }
    int data = q->head->data;
    Node* temp = q->head;
    q->head = q->head->next;
    free(temp);
    q->size--;
    return data;
}

/* Function to print the queue */
void print_queue(Queue* q) {
    if (q == NULL) {
        printf("Queue is empty!\n");
        return;
    }
    Node* current = q->head;
    while (current!= NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

int main() {
    Queue* q = create_queue();
    if (q == NULL) {
        return 1;
    }

    enqueue(q, 10);
    enqueue(q, 20);
    enqueue(q, 30);
    enqueue(q, 40);
    enqueue(q, 50);

    print_queue(q);

    printf("%d\n", dequeue(q));
    printf("%d\n", dequeue(q));
    printf("%d\n", dequeue(q));
    printf("%d\n", dequeue(q));
    printf("%d\n", dequeue(q));

    print_queue(q);

    return 0;
}