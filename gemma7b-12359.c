//Gemma-7B DATASET v1.0 Category: Data structures visualization ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct Node {
    int data;
    struct Node* next;
} Node;

int main() {
    Node* head = NULL;
    int i, n, r;
    srand(time(NULL));

    // Create a linked list of random numbers
    for (i = 0; i < MAX_SIZE; i++) {
        n = rand() % 100;
        insertAtTail(&head, n);
    }

    // Traverse the linked list and print the data of each node
    r = traverseList(head);
    if (r == 0) {
        printf("List traversal successful!\n");
    } else {
        printf("Error during list traversal.\n");
    }

    return 0;
}

void insertAtTail(Node** head, int data) {
    Node* newNode = malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
    } else {
        (*head)->next = newNode;
    }
}

int traverseList(Node* head) {
    Node* current = head;
    while (current) {
        printf("%d ", current->data);
        current = current->next;
    }

    return 0;
}