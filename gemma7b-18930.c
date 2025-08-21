//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

typedef struct Node {
    int data;
    struct Node* next;
} Node;

Node* insert(Node* head, int data) {
    Node* newNode = malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        head->next = newNode;
    }

    return head;
}

void findRoute(Node* head, int target) {
    Node* current = head;
    while (current) {
        if (current->data == target) {
            printf("Route found: ");
            printPath(head, current);
            return;
        } else if (current->data > target) {
            current = current->next;
        } else {
            current = current->next;
        }
    }

    printf("No route found.\n");
}

void printPath(Node* head, Node* current) {
    while (current) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

int main() {
    Node* head = insert(NULL, 1);
    insert(head, 2);
    insert(head, 3);
    insert(head, 4);
    insert(head, 5);

    findRoute(head, 4);

    return 0;
}