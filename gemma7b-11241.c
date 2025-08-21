//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

typedef struct Node {
    int data;
    struct Node* next;
} Node;

void insertAtTail(Node** head, int data) {
    Node* newNode = malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
    } else {
        ((*head)->next = newNode);
        *head = newNode;
    }
}

int main() {
    Node* head = NULL;

    // Inserting data into the linked list
    insertAtTail(&head, 10);
    insertAtTail(&head, 20);
    insertAtTail(&head, 30);
    insertAtTail(&head, 40);
    insertAtTail(&head, 50);

    // Traversing the linked list
    Node* current = head;
    while (current) {
        printf("%d ", current->data);
        current = current->next;
    }

    // Finding the route in the maze
    int start = 10;
    int end = 50;

    // Create a visited list
    Node* visited = NULL;

    // Search for the route
    findRoute(head, start, end, visited);

    // Print the route
    printf("Route found: ");
    Node* temp = visited;
    while (temp) {
        printf("%d ", temp->data);
        temp = temp->next;
    }

    return 0;
}

void findRoute(Node* head, int start, int end, Node* visited) {
    // If the start node is the end node, return
    if (head->data == end) {
        visited->next = NULL;
        return;
    }

    // Mark the current node as visited
    insertAtTail(&visited, head);

    // Traverse the linked list
    Node* current = head->next;
    while (current) {
        // If the current node has not been visited and its data is equal to the next node, search for the route
        if (visited == NULL || current->data != visited->data) {
            findRoute(head, start, end, visited);
            insertAtTail(&visited, current);
        }
        current = current->next;
    }
}