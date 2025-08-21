//Gemma-7B DATASET v1.0 Category: Sorting ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct Node {
    char name[MAX_SIZE];
    struct Node* next;
} Node;

void insert(Node** head, char* name) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->name, name);
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
    } else {
        (*head)->next = newNode;
    }
}

void sort(Node** head) {
    Node* current = *head;
    Node* next = NULL;

    while (current) {
        next = current->next;
        while (next) {
            if (strcmp(current->name, next->name) > 0) {
                swap(current, next);
            }
            next = next->next;
        }
        current = current->next;
    }
}

void swap(Node* a, Node* b) {
    char temp[MAX_SIZE];
    strcpy(temp, a->name);
    strcpy(a->name, b->name);
    strcpy(b->name, temp);
}

int main() {
    Node* head = NULL;
    insert(&head, "Tom");
    insert(&head, "Jack");
    insert(&head, "Alice");
    insert(&head, "Peter");
    insert(&head, "Bob");

    sort(&head);

    Node* current = head;
    while (current) {
        printf("%s ", current->name);
        current = current->next;
    }

    return 0;
}