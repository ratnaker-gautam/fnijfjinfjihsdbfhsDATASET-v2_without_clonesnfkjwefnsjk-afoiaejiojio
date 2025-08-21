//GPT-4o-mini DATASET v1.0 Category: Linked list operations ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for a node.
struct Node {
    int data;
    struct Node* next;
};

// Function to create a new node.
struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (!newNode) {
        printf("Memory error\n");
        return NULL;
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// Function to insert a node at the beginning of the list.
void insertAtBeginning(struct Node** head_ref, int new_data) {
    struct Node* new_node = createNode(new_data);
    if (new_node == NULL) return;

    new_node->next = *head_ref;
    *head_ref = new_node;
}

// Function to insert a node at the end of the list.
void insertAtEnd(struct Node** head_ref, int new_data) {
    struct Node* new_node = createNode(new_data);
    if (new_node == NULL) return;

    if (*head_ref == NULL) {
        *head_ref = new_node;
        return;
    }

    struct Node* last = *head_ref;
    while (last->next != NULL) {
        last = last->next;
    }
    
    last->next = new_node;
}

// Function to delete a node by value.
void deleteNode(struct Node** head_ref, int key) {
    struct Node* temp = *head_ref;
    struct Node* prev = NULL;

    // If head node itself holds the key to be deleted.
    if (temp != NULL && temp->data == key) {
        *head_ref = temp->next; // Changed head
        free(temp); // Free old head
        return;
    }

    // Search for the key to be deleted.
    while (temp != NULL && temp->data != key) {
        prev = temp;
        temp = temp->next;
    }

    // If key was not present in linked list.
    if (temp == NULL) return;

    // Unlink the node from linked list.
    prev->next = temp->next;
    free(temp); // Free memory
}

// Function to print the linked list.
void printList(struct Node* node) {
    while (node != NULL) {
        printf("%d -> ", node->data);
        node = node->next;
    }
    printf("NULL\n");
}

// Function to clear the linked list.
void clearList(struct Node** head_ref) {
    struct Node* current = *head_ref;
    struct Node* next;

    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }

    *head_ref = NULL; // Set head to NULL
}

// Function to reverse the linked list.
void reverseList(struct Node** head_ref) {
    struct Node* prev = NULL;
    struct Node* current = *head_ref;
    struct Node* next = NULL;

    while (current != NULL) {
        next = current->next; // Store next node
        current->next = prev; // Reverse current node's pointer
        prev = current; // Move pointers one position forward
        current = next;
    }
    *head_ref = prev; // Reset head to the new first node
}

// Main function to demonstrate the linked list operations.
int main() {
    struct Node* head = NULL;

    // Insert elements
    insertAtEnd(&head, 10);
    insertAtEnd(&head, 20);
    insertAtBeginning(&head, 5);
    insertAtEnd(&head, 30);
    
    printf("Initial linked list: ");
    printList(head);

    // Delete an element
    deleteNode(&head, 20);
    printf("After deleting 20: ");
    printList(head);

    // Reverse the linked list
    reverseList(&head);
    printf("Reversed linked list: ");
    printList(head);

    // Clear the list
    clearList(&head);
    
    printf("Linked list after clearing: ");
    printList(head);
    
    return 0;
}