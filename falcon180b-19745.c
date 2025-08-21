//Falcon-180B DATASET v1.0 Category: Queue Implementation ; Style: funny
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct {
    int data;
    struct node* next;
} Node;

Node* front = NULL;
Node* rear = NULL;

void enqueue(int value) {
    Node* new_node = malloc(sizeof(Node));
    if (new_node == NULL) {
        printf("Sorry, I'm out of memory. Can't enqueue %d.\n", value);
        return;
    }
    new_node->data = value;
    new_node->next = NULL;
    if (rear == NULL) {
        front = rear = new_node;
        return;
    }
    rear->next = new_node;
    rear = new_node;
    printf("Enqueued %d. Queue length is now %d.\n", value, get_length());
}

int dequeue() {
    if (front == NULL) {
        printf("Sorry, the queue is empty. Can't dequeue anything.\n");
        return -1;
    }
    int value = front->data;
    Node* temp = front;
    front = front->next;
    free(temp);
    if (front == NULL) {
        rear = NULL;
    }
    printf("Dequeued %d. Queue length is now %d.\n", value, get_length());
    return value;
}

int peek() {
    if (front == NULL) {
        printf("Sorry, the queue is empty. Can't peek anything.\n");
        return -1;
    }
    return front->data;
}

int get_length() {
    int count = 0;
    Node* temp = front;
    while (temp!= NULL) {
        count++;
        temp = temp->next;
    }
    return count;
}

void print_queue() {
    Node* temp = front;
    printf("Queue: ");
    while (temp!= NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    enqueue(10);
    enqueue(20);
    enqueue(30);
    enqueue(40);
    enqueue(50);
    print_queue();
    printf("Dequeued %d. Queue length is now %d.\n", dequeue(), get_length());
    print_queue();
    printf("Dequeued %d. Queue length is now %d.\n", dequeue(), get_length());
    print_queue();
    printf("Dequeued %d. Queue length is now %d.\n", dequeue(), get_length());
    print_queue();
    printf("Dequeued %d. Queue length is now %d.\n", dequeue(), get_length());
    print_queue();
    printf("Dequeued %d. Queue length is now %d.\n", dequeue(), get_length());
    print_queue();
    return 0;
}