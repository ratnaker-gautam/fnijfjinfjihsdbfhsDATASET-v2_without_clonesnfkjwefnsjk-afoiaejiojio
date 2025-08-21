//Gemma-7B DATASET v1.0 Category: Memory Game ; Style: innovative
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 5

typedef struct Node {
    int data;
    struct Node* next;
} Node;

void insertAtTail(Node* head, int data) {
    Node* newNode = malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        head->next = newNode;
    }
}

int main() {
    Node* head = NULL;

    for (int i = 0; i < MAX_SIZE; i++) {
        insertAtTail(head, rand() % MAX_SIZE);
    }

    printf("Original list:");
    for (Node* current = head; current; current = current->next) {
        printf(" %d ", current->data);
    }

    printf("\nReversed list:");
    reverseList(head);
    for (Node* current = head; current; current = current->next) {
        printf(" %d ", current->data);
    }

    return 0;
}

void reverseList(Node* head) {
    Node* prev = NULL;
    Node* current = head;
    Node* next = NULL;

    while (current) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }

    head = prev;
}