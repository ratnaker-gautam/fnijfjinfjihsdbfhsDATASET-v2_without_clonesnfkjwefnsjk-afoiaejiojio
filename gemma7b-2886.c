//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 10

typedef struct Node {
    int x, y;
    struct Node* next;
} Node;

void insert(Node** head, int x, int y) {
    Node* newNode = malloc(sizeof(Node));
    newNode->x = x;
    newNode->y = y;
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
    } else {
        (*head)->next = newNode;
    }
}

void findRoute(Node* head, int targetX, int targetY) {
    while (head) {
        if (head->x == targetX && head->y == targetY) {
            printf("Path found!\n");
            return;
        } else if (head->x < targetX && head->y < targetY) {
            insert(head, head->x + 1, head->y);
        } else if (head->x > targetX && head->y > targetY) {
            insert(head, head->x - 1, head->y - 1);
        } else if (head->x < targetX && head->y > targetY) {
            insert(head, head->x + 1, head->y - 1);
        } else if (head->x > targetX && head->y < targetY) {
            insert(head, head->x - 1, head->y + 1);
        }
        head = head->next;
    }

    printf("No path found.\n");
}

int main() {
    Node* head = NULL;
    insert(&head, 0, 0);
    insert(&head, 1, 0);
    insert(&head, 2, 0);
    insert(&head, 3, 0);
    insert(&head, 4, 0);
    insert(&head, 5, 0);

    insert(&head, 0, 1);
    insert(&head, 1, 1);
    insert(&head, 2, 1);
    insert(&head, 3, 1);
    insert(&head, 4, 1);

    findRoute(head, 3, 3);

    return 0;
}