//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 10

typedef struct Node {
    int x;
    int y;
    struct Node* next;
} Node;

void insertNode(Node** head, int x, int y) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->x = x;
    newNode->y = y;
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
    } else {
        (*head)->next = newNode;
    }
}

int main() {
    Node* head = NULL;

    insertNode(&head, 0, 0);
    insertNode(&head, 1, 0);
    insertNode(&head, 2, 0);
    insertNode(&head, 3, 0);
    insertNode(&head, 4, 0);

    insertNode(&head, 0, 1);
    insertNode(&head, 1, 1);
    insertNode(&head, 2, 1);
    insertNode(&head, 3, 1);
    insertNode(&head, 4, 1);

    insertNode(&head, 0, 2);
    insertNode(&head, 1, 2);
    insertNode(&head, 2, 2);
    insertNode(&head, 3, 2);
    insertNode(&head, 4, 2);

    insertNode(&head, 0, 3);
    insertNode(&head, 1, 3);
    insertNode(&head, 2, 3);
    insertNode(&head, 3, 3);
    insertNode(&head, 4, 3);

    insertNode(&head, 0, 4);
    insertNode(&head, 1, 4);
    insertNode(&head, 2, 4);
    insertNode(&head, 3, 4);
    insertNode(&head, 4, 4);

    Node* current = head;
    while (current) {
        printf("(%d, %d)\n", current->x, current->y);
        current = current->next;
    }

    return 0;
}