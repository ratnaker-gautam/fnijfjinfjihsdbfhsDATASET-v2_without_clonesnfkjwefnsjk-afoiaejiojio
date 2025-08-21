//Falcon-180B DATASET v1.0 Category: Data mining ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DEPTH 10
#define MAX_BRANCHES 5

typedef struct node {
    int value;
    struct node *children[MAX_BRANCHES];
    int depth;
} Node;

void generate_random_tree(Node *node, int depth) {
    if (depth == 0) {
        node->value = rand() % 100;
        return;
    }

    int num_children = rand() % (MAX_BRANCHES - 1) + 1;
    for (int i = 0; i < num_children; i++) {
        node->children[i] = (Node *)malloc(sizeof(Node));
        generate_random_tree(node->children[i], depth - 1);
    }
}

void print_tree(Node *node, int depth) {
    if (node == NULL) {
        return;
    }

    for (int i = 0; i < depth; i++) {
        printf("  ");
    }
    printf("%d\n", node->value);

    for (int i = 0; i < MAX_BRANCHES; i++) {
        if (node->children[i]!= NULL) {
            print_tree(node->children[i], depth + 1);
        }
    }
}

int main() {
    srand(time(NULL));

    Node root = {0};
    generate_random_tree(&root, MAX_DEPTH);
    print_tree(&root, 0);

    return 0;
}