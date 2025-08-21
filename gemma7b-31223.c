//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct Node {
    int data;
    struct Node* next;
} Node;

void insert(Node** head, int data) {
    Node* newNode = malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
    } else {
        (*head)->next = newNode;
    }
}

void findRoute(Node* head, int target) {
    Node* current = head;

    while (current) {
        if (current->data == target) {
            printf("Route found: ");
            printPath(current);
            return;
        } else if (current->data < target) {
            current = current->next;
        }
    }

    printf("No route found.\n");
}

void printPath(Node* current) {
    printf("%d ", current->data);

    if (current->next) {
        printPath(current->next);
    } else {
        printf("\n");
    }
}

int main() {
    Node* head = NULL;

    insert(&head, 10);
    insert(&head, 20);
    insert(&head, 30);
    insert(&head, 40);
    insert(&head, 50);

    findRoute(head, 40);

    return 0;
}