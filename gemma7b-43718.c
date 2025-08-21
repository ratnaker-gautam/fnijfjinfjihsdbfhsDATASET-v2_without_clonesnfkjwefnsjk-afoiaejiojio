//Gemma-7B DATASET v1.0 Category: Data structures visualization ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct Node {
    int data;
    struct Node* next;
    struct Node* prev;
} Node;

struct Forest {
    Node* root;
    int size;
};

void insert(struct Forest* forest, int data) {
    Node* newNode = malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    newNode->prev = NULL;

    if (forest->root == NULL) {
        forest->root = newNode;
    } else {
        Node* current = forest->root;
        Node* previous = NULL;

        while (current) {
            if (data < current->data) {
                previous = current;
                current = current->next;
            } else if (data > current->data) {
                current = current->next;
            } else {
                printf("Error: Data already exists.\n");
                return;
            }
        }

        previous->next = newNode;
        newNode->prev = previous;
    }

    forest->size++;
}

void traverse(struct Forest* forest) {
    Node* current = forest->root;

    while (current) {
        printf("%d ", current->data);
        current = current->next;
    }

    printf("\n");
}

int main() {
    struct Forest* forest = malloc(sizeof(struct Forest));
    forest->root = NULL;
    forest->size = 0;

    insert(forest, 5);
    insert(forest, 2);
    insert(forest, 8);
    insert(forest, 3);
    insert(forest, 7);
    insert(forest, 4);

    traverse(forest);

    return 0;
}