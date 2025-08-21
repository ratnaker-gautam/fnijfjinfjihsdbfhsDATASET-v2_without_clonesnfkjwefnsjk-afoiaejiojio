//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    struct Node* next;
    char data;
} Node;

void insert(Node* head, char data) {
    Node* newNode = malloc(sizeof(Node));
    newNode->next = head;
    newNode->data = data;
    head = newNode;
}

int main() {
    Node* head = NULL;
    insert(head, 'a');
    insert(head, 'b');
    insert(head, 'c');
    insert(head, 'd');
    insert(head, 'e');

    printf("Original list:");
    traverse(head);

    printf("\nReversed list:");
    reverse(head);
    traverse(head);

    return 0;
}

void traverse(Node* head) {
    while (head) {
        printf("%c ", head->data);
        head = head->next;
    }
    printf("\n");
}

void reverse(Node* head) {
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