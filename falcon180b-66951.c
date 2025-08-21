//Falcon-180B DATASET v1.0 Category: Educational ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

// Create a node structure for the linked list
typedef struct node {
    char data[MAX_SIZE];
    struct node* next;
} Node;

// Function prototypes
Node* createNode(char* data);
void addNode(Node** head, char* data);
void printList(Node* head);
void freeList(Node* head);

int main() {
    Node* head = NULL;
    char input[MAX_SIZE];

    // Prompt the user to enter data for the linked list
    printf("Enter data for the linked list (enter 'done' when finished):\n");

    // Read input from the user
    while (fgets(input, MAX_SIZE, stdin)!= NULL) {
        if (strcmp(input, "done") == 0) {
            break;
        }

        // Create a new node with the input data
        Node* newNode = createNode(input);

        // Add the new node to the end of the list
        addNode(&head, input);
    }

    // Print the linked list
    printf("Linked list:\n");
    printList(head);

    // Free the memory used by the linked list
    freeList(head);

    return 0;
}

// Create a new node with the given data
Node* createNode(char* data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Error: Failed to allocate memory for new node.\n");
        exit(1);
    }

    strncpy(newNode->data, data, MAX_SIZE);
    newNode->next = NULL;

    return newNode;
}

// Add a new node to the end of the list
void addNode(Node** head, char* data) {
    Node* newNode = createNode(data);
    Node* temp = *head;

    // If the list is empty, set the new node as the head
    if (*head == NULL) {
        *head = newNode;
        return;
    }

    // Traverse the list to find the last node
    while (temp->next!= NULL) {
        temp = temp->next;
    }

    // Add the new node to the end of the list
    temp->next = newNode;
}

// Print the linked list
void printList(Node* head) {
    Node* temp = head;

    // Traverse the list and print each node's data
    while (temp!= NULL) {
        printf("%s -> ", temp->data);
        temp = temp->next;
    }

    printf("NULL\n");
}

// Free the memory used by the linked list
void freeList(Node* head) {
    Node* temp = head;

    // Traverse the list and free each node's memory
    while (temp!= NULL) {
        Node* next = temp->next;
        free(temp);
        temp = next;
    }
}