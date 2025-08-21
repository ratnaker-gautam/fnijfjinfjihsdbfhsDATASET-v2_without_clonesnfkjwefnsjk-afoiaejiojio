//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 10

typedef struct Node {
    char data;
    struct Node* next;
} Node;

struct Node* insertAtTail(struct Node* head, char data) {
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

void findRoute(struct Node* head, char target) {
    struct Node* current = head;
    while (current) {
        if (current->data == target) {
            printf("Route found: ");
            printPath(head, target);
            return;
        } else if (current->next) {
            current = current->next;
        } else {
            return;
        }
    }

    printf("Target not found.\n");
}

void printPath(struct Node* head, char target) {
    struct Node* current = head;
    while (current) {
        if (current->data == target) {
            printf("%c ", current->data);
            return;
        } else if (current->next) {
            current = current->next;
        } else {
            return;
        }
    }

    printf("Target not found.\n");
}

int main() {
    struct Node* head = NULL;
    insertAtTail(head, 'a');
    insertAtTail(head, 'b');
    insertAtTail(head, 'c');
    insertAtTail(head, 'd');
    insertAtTail(head, 'e');

    findRoute(head, 'c');

    return 0;
}