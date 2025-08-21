//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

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

int findPath(Node* head, int targetX, int targetY) {
    while (head) {
        if (head->x == targetX && head->y == targetY) {
            return 1;
        } else if (head->x > targetX || head->y > targetY) {
            return 0;
        } else {
            insertNode(&head, head->x + 1, head->y);
            insertNode(&head, head->x - 1, head->y);
            insertNode(&head, head->x, head->y + 1);
            insertNode(&head, head->x, head->y - 1);
            head = head->next;
        }
    }

    return 0;
}

int main() {
    Node* head = NULL;
    insertNode(&head, 0, 0);
    insertNode(&head, 1, 0);
    insertNode(&head, 2, 0);
    insertNode(&head, 3, 0);
    insertNode(&head, 0, 1);
    insertNode(&head, 1, 1);
    insertNode(&head, 2, 1);
    insertNode(&head, 3, 1);
    insertNode(&head, 0, 2);
    insertNode(&head, 1, 2);
    insertNode(&head, 2, 2);
    insertNode(&head, 3, 2);

    if (findPath(head, 2, 2) == 1) {
        printf("Path found!");
    } else {
        printf("Path not found!");
    }

    return 0;
}