//GPT-4o-mini DATASET v1.0 Category: Linked list operations ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for linked list node
struct Node {
    char data[100];
    struct Node* next;
};

// Function to create a new node
struct Node* createNode(const char* data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        fprintf(stderr, "Error: Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    strncpy(newNode->data, data, 99);
    newNode->data[99] = '\0';  // Ensure null termination
    newNode->next = NULL;
    return newNode;
}

// Function to add a node at the end of the list
void appendNode(struct Node** head, const char* data) {
    struct Node* newNode = createNode(data);
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    struct Node* current = *head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = newNode;
}

// Function to delete a node by key
void deleteNode(struct Node** head, const char* key) {
    struct Node *temp = *head, *prev = NULL;

    // If the head node itself holds the key
    if (temp != NULL && strcmp(temp->data, key) == 0) {
        *head = temp->next; // Changed head
        free(temp); // free old head
        return;
    }

    // Search for the key to be deleted
    while (temp != NULL && strcmp(temp->data, key) != 0) {
        prev = temp;
        temp = temp->next;
    }

    // If key was not present in linked list
    if (temp == NULL) {
        printf("Key '%s' not found in the list.\n", key);
        return;
    }

    // Unlink the node from linked list
    prev->next = temp->next;
    free(temp); // Free memory
}

// Function to display the linked list
void displayList(struct Node* node) {
    if (node == NULL) {
        printf("The list is empty.\n");
        return;
    }
    printf("Linked List:\n");
    while (node != NULL) {
        printf("%s -> ", node->data);
        node = node->next;
    }
    printf("NULL\n");
}

// Function to free the linked list
void freeList(struct Node* head) {
    struct Node* current = head;
    struct Node* next;

    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
}

// Main function to demonstrate linked list operations
int main() {
    struct Node* head = NULL;

    appendNode(&head, "Node1");
    appendNode(&head, "Node2");
    appendNode(&head, "Node3");

    displayList(head);

    printf("Deleting Node2...\n");
    deleteNode(&head, "Node2");
    displayList(head);

    printf("Trying to delete non-existing node...\n");
    deleteNode(&head, "Node4");

    freeList(head); // Free the entire list before exiting
    return 0;
}