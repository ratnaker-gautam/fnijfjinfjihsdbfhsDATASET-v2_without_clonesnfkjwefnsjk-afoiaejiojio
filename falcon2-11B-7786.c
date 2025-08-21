//Falcon2-11B DATASET v1.0 Category: Memory management ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a node in a linked list
struct Node {
    int data;
    struct Node* next;
};

// Function to insert a node at the beginning of a linked list
struct Node* insertNodeAtBeginning(struct Node** head, int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    newNode->data = data;
    newNode->next = *head;
    *head = newNode;
    return newNode;
}

// Function to delete a node from a linked list
void deleteNode(struct Node** head, int data) {
    struct Node* current = *head;
    struct Node* prev = NULL;
    while (current!= NULL && current->data!= data) {
        prev = current;
        current = current->next;
    }
    if (current == NULL) {
        fprintf(stderr, "Node not found in linked list\n");
        exit(EXIT_FAILURE);
    }
    if (prev == NULL) {
        *head = current->next;
        free(current);
    } else {
        prev->next = current->next;
        free(current);
    }
}

int main() {
    struct Node* head = NULL;
    int data = 10;

    // Insert a node at the beginning of the linked list
    head = insertNodeAtBeginning(&head, data);

    // Delete the node from the linked list
    deleteNode(&head, data);

    // Free the memory allocated for the deleted node
    free(head);

    return 0;
}