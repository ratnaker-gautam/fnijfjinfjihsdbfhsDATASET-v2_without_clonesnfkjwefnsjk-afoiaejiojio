//GEMINI-pro DATASET v1.0 Category: Linked list operations ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

// Node structure
struct Node {
    int data;
    struct Node *next;
};

// Function to create a new node
struct Node *createNode(int data) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Error: Could not allocate memory for new node.\n");
        return NULL;
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// Function to insert a node at the beginning of the linked list
void insertAtBeginning(struct Node **head, int data) {
    struct Node *newNode = createNode(data);
    if (newNode == NULL) {
        return;
    }
    newNode->next = *head;
    *head = newNode;
}

// Function to insert a node at the end of the linked list
void insertAtEnd(struct Node **head, int data) {
    struct Node *newNode = createNode(data);
    if (newNode == NULL) {
        return;
    }
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    struct Node *temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
}

// Function to insert a node after a given node
void insertAfter(struct Node *prevNode, int data) {
    if (prevNode == NULL) {
        printf("Error: Previous node cannot be NULL.\n");
        return;
    }
    struct Node *newNode = createNode(data);
    if (newNode == NULL) {
        return;
    }
    newNode->next = prevNode->next;
    prevNode->next = newNode;
}

// Function to delete a node from the beginning of the linked list
void deleteFromBeginning(struct Node **head) {
    if (*head == NULL) {
        printf("Error: Linked list is empty.\n");
        return;
    }
    struct Node *temp = *head;
    *head = (*head)->next;
    free(temp);
}

// Function to delete a node from the end of the linked list
void deleteFromEnd(struct Node **head) {
    if (*head == NULL) {
        printf("Error: Linked list is empty.\n");
        return;
    }
    if ((*head)->next == NULL) {
        free(*head);
        *head = NULL;
        return;
    }
    struct Node *temp = *head;
    while (temp->next->next != NULL) {
        temp = temp->next;
    }
    free(temp->next);
    temp->next = NULL;
}

// Function to delete a node after a given node
void deleteAfter(struct Node *prevNode) {
    if (prevNode == NULL) {
        printf("Error: Previous node cannot be NULL.\n");
        return;
    }
    if (prevNode->next == NULL) {
        printf("Error: Node to be deleted does not exist.\n");
        return;
    }
    struct Node *temp = prevNode->next;
    prevNode->next = temp->next;
    free(temp);
}

// Function to search for a node in the linked list
struct Node *search(struct Node *head, int data) {
    while (head != NULL) {
        if (head->data == data) {
            return head;
        }
        head = head->next;
    }
    return NULL;
}

// Function to print the linked list
void printLinkedList(struct Node *head) {
    while (head != NULL) {
        printf("%d -> ", head->data);
        head = head->next;
    }
    printf("NULL\n");
}

int main() {
    // Create an empty linked list
    struct Node *head = NULL;

    // Insert some nodes into the linked list
    insertAtBeginning(&head, 10);
    insertAtBeginning(&head, 20);
    insertAtEnd(&head, 30);
    insertAtEnd(&head, 40);
    insertAfter(head, 25);

    // Print the linked list
    printf("Linked list before deletion:\n");
    printLinkedList(head);

    // Delete a node from the beginning of the linked list
    deleteFromBeginning(&head);

    // Delete a node from the end of the linked list
    deleteFromEnd(&head);

    // Delete a node after a given node
    deleteAfter(head);

    // Print the linked list
    printf("Linked list after deletion:\n");
    printLinkedList(head);

    // Search for a node in the linked list
    struct Node *foundNode = search(head, 30);
    if (foundNode != NULL) {
        printf("Node found: %d\n", foundNode->data);
    } else {
        printf("Node not found.\n");
    }

    // Free the memory allocated for the linked list
    struct Node *temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }

    return 0;
}