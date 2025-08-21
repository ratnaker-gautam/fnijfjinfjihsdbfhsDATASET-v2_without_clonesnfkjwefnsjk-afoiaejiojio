//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Node structure definition
typedef struct node {
    int num;
    struct node *next;
} Node;

// Function declarations
void addNode(Node **head, int data);
void printList(Node *head);
void deleteList(Node **head);

int main() {
    Node *head = NULL;

    // Add nodes to the list
    addNode(&head, 1);
    addNode(&head, 2);
    addNode(&head, 3);
    addNode(&head, 4);
    addNode(&head, 5);

    // Print the list
    printf("Original list:\n");
    printList(head);

    // Delete nodes from the list
    deleteNode(&head, 2);
    deleteNode(&head, 4);

    // Print the updated list
    printf("\nList after deleting nodes 2 and 4:\n");
    printList(head);

    return 0;
}

// Function to add a node to the list
void addNode(Node **head, int data) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->num = data;
    newNode->next = *head;
    *head = newNode;
}

// Function to print the list
void printList(Node *head) {
    while (head!= NULL) {
        printf("%d ", head->num);
        head = head->next;
    }
    printf("\n");
}

// Function to delete a node from the list
void deleteNode(Node **head, int data) {
    Node *temp = *head, *prev;

    if (temp!= NULL && temp->num == data) {
        *head = temp->next;
        free(temp);
        return;
    }

    while (temp!= NULL && temp->num!= data) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL)
        return;

    prev->next = temp->next;
    free(temp);
}