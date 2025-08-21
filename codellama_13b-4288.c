//Code Llama-13B DATASET v1.0 Category: Linked list operations ; Style: peaceful
// Linked list operations example program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Linked list structure
typedef struct node {
    int data;
    struct node *next;
} node;

// Function to create a new node
node* createNode(int data) {
    node *newNode = (node*)malloc(sizeof(node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// Function to insert a node at the beginning of the list
void insertAtBeginning(node **head, int data) {
    node *newNode = createNode(data);
    newNode->next = *head;
    *head = newNode;
}

// Function to insert a node at the end of the list
void insertAtEnd(node **head, int data) {
    node *newNode = createNode(data);
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    node *curr = *head;
    while (curr->next != NULL) {
        curr = curr->next;
    }
    curr->next = newNode;
}

// Function to insert a node after a given node
void insertAfter(node **head, int data, int key) {
    node *newNode = createNode(data);
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    node *curr = *head;
    while (curr->next != NULL) {
        if (curr->data == key) {
            newNode->next = curr->next;
            curr->next = newNode;
            return;
        }
        curr = curr->next;
    }
    if (curr->data == key) {
        newNode->next = curr->next;
        curr->next = newNode;
    }
}

// Function to delete a node from the list
void deleteNode(node **head, int data) {
    if (*head == NULL) {
        return;
    }
    node *curr = *head;
    if (curr->data == data) {
        *head = curr->next;
        free(curr);
        return;
    }
    while (curr->next != NULL) {
        if (curr->next->data == data) {
            node *temp = curr->next;
            curr->next = temp->next;
            free(temp);
            return;
        }
        curr = curr->next;
    }
}

// Function to display the list
void display(node *head) {
    node *curr = head;
    while (curr != NULL) {
        printf("%d ", curr->data);
        curr = curr->next;
    }
    printf("\n");
}

int main() {
    node *head = NULL;

    insertAtBeginning(&head, 1);
    insertAtEnd(&head, 2);
    insertAtBeginning(&head, 3);
    insertAtEnd(&head, 4);
    insertAfter(&head, 5, 3);
    insertAfter(&head, 6, 4);
    deleteNode(&head, 2);
    display(head);

    return 0;
}