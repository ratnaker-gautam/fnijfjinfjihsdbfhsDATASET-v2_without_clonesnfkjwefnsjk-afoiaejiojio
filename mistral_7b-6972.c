//MISTRAL-7B DATASET v1.0 Category: Linked list operations ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LIST_SIZE 100
#define ELEMENT_SIZE 100

typedef struct Node {
    int id;
    char name[ELEMENT_SIZE];
    struct Node* next;
} Node;

Node* createNode(int id, char* name) {
    Node* newNode = (Node*) malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Memory error\n");
        return NULL;
    }
    strcpy(newNode->name, name);
    newNode->id = id;
    newNode->next = NULL;
    return newNode;
}

void printList(Node* head) {
    Node* current = head;
    printf("ID\tName\n");
    while (current != NULL) {
        printf("%d\t%s\n", current->id, current->name);
        current = current->next;
    }
}

void append(Node** head, int id, char* name) {
    Node* newNode = createNode(id, name);
    if (*head == NULL) {
        *head = newNode;
    } else {
        Node* current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }
}

void deleteNode(Node** head, int id) {
    Node* current = *head;
    Node* previous = NULL;

    if (current != NULL && current->id == id) {
        *head = current->next;
        free(current);
        return;
    }

    while (current != NULL && current->id != id) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        return;
    }

    previous->next = current->next;
    free(current);
}

int main() {
    Node* head = NULL;

    append(&head, 1, "John Doe");
    append(&head, 2, "Jane Doe");
    append(&head, 3, "Mike Smith");

    printList(head);

    deleteNode(&head, 2);

    printList(head);

    return 0;
}