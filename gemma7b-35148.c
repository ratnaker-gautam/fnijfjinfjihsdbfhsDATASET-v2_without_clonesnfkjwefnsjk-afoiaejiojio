//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

typedef struct Node {
    int data;
    struct Node* next;
} Node;

void insertAtTail(Node** head, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
    } else {
        (*head)->next = newNode;
    }
}

int main() {
    Node* head = NULL;

    insertAtTail(&head, 1);
    insertAtTail(&head, 2);
    insertAtTail(&head, 3);
    insertAtTail(&head, 4);
    insertAtTail(&head, 5);

    // Traverse the linked list
    Node* current = head;
    while (current) {
        printf("%d ", current->data);
        current = current->next;
    }

    // Find the route from node 1 to node 5
    findRoute(head, 1, 5);

    return 0;
}

void findRoute(Node* head, int start, int end) {
    // Search for the start node
    Node* current = head;
    while (current && current->data != start) {
        current = current->next;
    }

    // If the start node is not found, return
    if (current == NULL) {
        return;
    }

    // Traverse the linked list from the start node to the end node
    current = current->next;
    while (current && current->data != end) {
        current = current->next;
    }

    // If the end node is found, print the route
    if (current) {
        printf("Route: ");
        Node* temp = current;
        while (temp) {
            printf("%d ", temp->data);
            temp = temp->next;
        }
    } else {
        printf("No route found");
    }
}