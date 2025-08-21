//GPT-4o-mini DATASET v1.0 Category: Linked list operations ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a node of the linked list
struct Node {
    char data[100];
    struct Node* next;
};

// Function to create a new node
struct Node* createNode(const char* data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (!newNode) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    strcpy(newNode->data, data);
    newNode->next = NULL;
    return newNode;
}

// Function to insert a node at the end
void insertAtEnd(struct Node** head, const char* data) {
    struct Node* newNode = createNode(data);
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    struct Node* temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
}

// Function to display the linked list
void displayList(struct Node* head) {
    struct Node* temp = head;
    printf("The Linked List is:\n");
    while (temp != NULL) {
        printf(" -> %s", temp->data);
        temp = temp->next;
    }
    printf(" -> NULL\n");
}

// Function to delete a node by value
void deleteNode(struct Node** head, const char* data) {
    struct Node* temp = *head, *prev = NULL;

    // If the head node itself holds the data to be deleted
    if (temp != NULL && strcmp(temp->data, data) == 0) {
        *head = temp->next;
        free(temp);
        return;
    }

    // Search for the data to be deleted
    while (temp != NULL && strcmp(temp->data, data) != 0) {
        prev = temp;
        temp = temp->next;
    }

    // If the data was not present in the list
    if (temp == NULL) {
        printf("Data '%s' not found in the list.\n", data);
        return;
    }

    // Unlink the node from linked list
    prev->next = temp->next;
    free(temp);
}

// Function to clean up the linked list
void freeList(struct Node** head) {
    struct Node* current = *head;
    struct Node* nextNode;

    while (current != NULL) {
        nextNode = current->next;
        free(current);
        current = nextNode;
    }

    *head = NULL;
}

// Main function to demonstrate linked list operations
int main() {
    struct Node* head = NULL;

    // Insert elements into the linked list
    insertAtEnd(&head, "First Node");
    insertAtEnd(&head, "Second Node");
    insertAtEnd(&head, "Third Node");
    insertAtEnd(&head, "Fourth Node");

    // Display the list
    displayList(head);

    // Delete a node by value
    char valueToDelete[100];
    printf("Enter value to delete: ");
    scanf("%s", valueToDelete);
    deleteNode(&head, valueToDelete);

    // Display the list after deletion
    displayList(head);

    // Clean up the list
    freeList(&head);
    printf("The linked list has been freed.\n");

    return 0;
}