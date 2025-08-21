//Gemma-7B DATASET v1.0 Category: Sorting ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct Node {
    char data;
    struct Node* next;
} Node;

void insertAtTail(Node* head, char data) {
    Node* newNode = malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        head->next = newNode;
    }

    head = newNode;
}

void sortByData(Node* head) {
    Node* current = head;
    Node* previous = NULL;

    while (current) {
        Node* next = current->next;

        if (previous && current->data < previous->data) {
            swap(current, previous);
        }

        previous = current;
        current = next;
    }

    head = previous;
}

void swap(Node* a, Node* b) {
    char temp = a->data;
    a->data = b->data;
    b->data = temp;
}

int main() {
    Node* head = NULL;

    insertAtTail(head, 'a');
    insertAtTail(head, 'c');
    insertAtTail(head, 'e');
    insertAtTail(head, 'b');

    sortByData(head);

    Node* current = head;
    while (current) {
        printf("%c ", current->data);
        current = current->next;
    }

    printf("\n");

    return 0;
}