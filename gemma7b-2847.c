//Gemma-7B DATASET v1.0 Category: Database Indexing System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INDEX 10

typedef struct Node {
    char name[20];
    struct Node* next;
} Node;

int main() {
    Node* head = NULL;
    int index = 0;

    // Insert nodes into the linked list
    insertNode(&head, "John Doe");
    insertNode(&head, "Jane Doe");
    insertNode(&head, "Peter Pan");

    // Create an index array
    char** indexArray = (char**)malloc(MAX_INDEX * sizeof(char*));

    // Index the nodes
    indexNodes(&head, indexArray, &index);

    // Print the indexed nodes
    for (int i = 0; i < index; i++) {
        printf("%s ", indexArray[i]);
    }

    free(indexArray);
    return 0;
}

void insertNode(Node** head, char* name) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->name, name);
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
    } else {
        (*head)->next = newNode;
    }
}

void indexNodes(Node* head, char** indexArray, int* index) {
    int i = 0;
    Node* current = head;

    while (current) {
        indexArray[*index] = current->name;
        *index++;
        current = current->next;
    }
}