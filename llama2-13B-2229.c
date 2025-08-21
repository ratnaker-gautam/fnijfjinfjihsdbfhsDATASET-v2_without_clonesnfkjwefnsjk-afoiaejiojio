//LLAMA2-13B DATASET v1.0 Category: Linked list operations ; Style: complex
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a node in the linked list
struct Node {
    int data;
    struct Node* next;
};

// Function to create a new node with a given value
struct Node* newNode(int value) {
    struct Node* node = malloc(sizeof(struct Node));
    node->data = value;
    node->next = NULL;
    return node;
}

// Function to insert a node at the beginning of the list
struct Node* insertNode(struct Node** head_ref, int value) {
    struct Node* new_node = newNode(value);
    new_node->next = *head_ref;
    *head_ref = new_node;
    return new_node;
}

// Function to insert a node at the end of the list
struct Node* insertNodeAtEnd(struct Node** head_ref, int value) {
    struct Node* current = *head_ref;
    struct Node* new_node = newNode(value);
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = new_node;
    new_node->next = NULL;
    return new_node;
}

// Function to remove the first occurrence of a given value in the list
struct Node* removeFirstOccurrence(struct Node** head_ref, int value) {
    struct Node* current = *head_ref;
    struct Node* previous = NULL;
    while (current != NULL) {
        if (current->data == value) {
            if (previous == NULL) {
                *head_ref = current->next;
            } else {
                previous->next = current->next;
            }
            free(current);
            return current;
        }
        previous = current;
        current = current->next;
    }
    return NULL;
}

// Function to remove all occurrences of a given value in the list
struct Node* removeAllOccurrences(struct Node** head_ref, int value) {
    struct Node* current = *head_ref;
    struct Node* previous = NULL;
    while (current != NULL) {
        if (current->data == value) {
            if (previous == NULL) {
                *head_ref = current->next;
            } else {
                previous->next = current->next;
            }
            free(current);
        }
        previous = current;
        current = current->next;
    }
    return previous;
}

int main() {
    struct Node* head = NULL;
    head = insertNodeAtEnd(&head, 5);
    head = insertNodeAtEnd(&head, 2);
    head = insertNodeAtEnd(&head, 8);
    head = insertNodeAtEnd(&head, 3);
    head = insertNodeAtEnd(&head, 1);
    head = removeFirstOccurrence(&head, 3);
    head = removeAllOccurrences(&head, 8);
    printf("The linked list is: ");
    currentNode(head);
    return 0;
}

// Utility function to print the nodes of the linked list
void currentNode(struct Node* current) {
    if (current == NULL) {
        printf("(null)");
    } else {
        printf("%d ", current->data);
        currentNode(current->next);
    }
}