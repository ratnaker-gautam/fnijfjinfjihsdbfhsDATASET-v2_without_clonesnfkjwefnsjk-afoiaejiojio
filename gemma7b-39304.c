//Gemma-7B DATASET v1.0 Category: Database simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct Node {
    int data;
    struct Node* next;
} Node;

int main() {

    // Create a linked list
    Node* head = NULL;

    // Simulate database operations
    for (int i = 0; i < MAX_SIZE; i++) {
        // Insert a node at the end
        insertNode(&head, i);

        // Print the list
        printNodes(head);
    }

    return 0;
}

void insertNode(Node** head, int data) {
    // Allocate memory for a new node
    Node* newNode = (Node*)malloc(sizeof(Node));

    // Set the node's data
    newNode->data = data;

    // If the list is empty, make the new node the head
    if (*head == NULL) {
        *head = newNode;
    } else {
        // Traverse the list until the last node is reached
        Node* tail = *head;
        while (tail->next != NULL) {
            tail = tail->next;
        }

        // Insert the new node at the end
        tail->next = newNode;
    }
}

void printNodes(Node* head) {
    // Traverse the list and print each node's data
    while (head) {
        printf("%d ", head->data);
        head = head->next;
    }

    printf("\n");
}