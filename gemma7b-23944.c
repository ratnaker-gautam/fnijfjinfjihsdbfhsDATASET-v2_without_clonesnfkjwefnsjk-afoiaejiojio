//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

typedef struct Node {
    int data;
    struct Node* next;
} Node;

struct Node* insert(struct Node* head, int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        head->next = newNode;
    }

    return head;
}

void findRoute(struct Node* head, int target) {
    struct Node* current = head;
    struct Node* previous = NULL;

    while (current) {
        if (current->data == target) {
            printf("The route to target is: ");
            printRoute(previous, current);
            return;
        } else if (current->data < target) {
            previous = current;
            current = current->next;
        } else {
            current = current->next;
        }
    }

    printf("Target not found.");
}

void printRoute(struct Node* previous, struct Node* current) {
    if (previous) {
        printf("%d ", previous->data);
    }

    printf("%d ", current->data);

    if (current->next) {
        printRoute(current, current->next);
    }
}

int main() {
    struct Node* head = insert(NULL, 1);
    insert(head, 2);
    insert(head, 3);
    insert(head, 4);
    insert(head, 5);
    insert(head, 6);
    insert(head, 7);
    insert(head, 8);
    insert(head, 9);
    insert(head, 10);

    findRoute(head, 6);

    return 0;
}