//Gemma-7B DATASET v1.0 Category: Graph representation ; Style: irregular
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define MAX_CHILDREN 10
#define MAX_NAME_LENGTH 255

typedef struct Node {
    char name[MAX_NAME_LENGTH];
    struct Node* children[MAX_CHILDREN];
    int numChildren;
} Node;

int main() {
    Node* root = NULL;
    root = malloc(sizeof(Node));
    root->numChildren = 0;

    Node* child1 = malloc(sizeof(Node));
    strcpy(child1->name, "John");
    child1->numChildren = 0;

    Node* child2 = malloc(sizeof(Node));
    strcpy(child2->name, "Mary");
    child2->numChildren = 0;

    Node* child3 = malloc(sizeof(Node));
    strcpy(child3->name, "Bob");
    child3->numChildren = 0;

    root->children[0] = child1;
    root->children[1] = child2;
    root->children[2] = child3;

    root->numChildren = 3;

    child1->children[0] = malloc(sizeof(Node));
    strcpy(child1->children[0]->name, "Alice");
    child1->children[0]->numChildren = 0;

    child1->numChildren++;

    child2->children[0] = malloc(sizeof(Node));
    strcpy(child2->children[0]->name, "Tom");
    child2->children[0]->numChildren = 0;

    child2->numChildren++;

    child3->children[0] = malloc(sizeof(Node));
    strcpy(child3->children[0]->name, "Sophia");
    child3->children[0]->numChildren = 0;

    child3->numChildren++;

    printf("Printing nodes of the graph:\n");
    printNodes(root);

    return 0;
}

void printNodes(Node* node) {
    printf("%s ", node->name);

    for (int i = 0; i < node->numChildren; i++) {
        printNodes(node->children[i]);
    }

    printf("\n");
}