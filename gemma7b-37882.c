//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct Node {
    char data;
    struct Node* next;
} Node;

void insert(Node** head, char data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
    } else {
        (*head)->next = newNode;
    }
}

void findRoute(Node* head, char target) {
    Node* current = head;

    while (current) {
        if (current->data == target) {
            printf("Route found: ");
            printPath(current);
            return;
        } else if (current->data > target) {
            current = current->next;
        } else {
            current = current->next;
        }
    }

    printf("Target not found.");
}

void printPath(Node* node) {
    printf("%c ", node->data);

    if (node->next) {
        printPath(node->next);
    }
}

int main() {
    Node* head = NULL;
    insert(&head, 'a');
    insert(&head, 'b');
    insert(&head, 'c');
    insert(&head, 'd');
    insert(&head, 'e');

    findRoute(head, 'c');

    return 0;
}