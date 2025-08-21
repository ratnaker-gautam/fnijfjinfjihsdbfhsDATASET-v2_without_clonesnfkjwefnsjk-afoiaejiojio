//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: careful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define TAB_WIDTH 4

struct Node {
    char *name;
    char *value;
    struct Node *next;
};

struct Tree {
    struct Node *root;
};

void insert_node(struct Tree *tree, char *name, char *value) {
    struct Node *new_node = malloc(sizeof(struct Node));
    new_node->name = name;
    new_node->value = value;
    new_node->next = NULL;

    if (!tree->root) {
        tree->root = new_node;
    } else {
        struct Node *current = tree->root;
        while (current->next) {
            current = current->next;
        }
        current->next = new_node;
    }
}

void print_tree(struct Tree *tree) {
    if (!tree->root) {
        printf("Empty tree\n");
        return;
    }

    struct Node *current = tree->root;
    printf("Tree:\n");
    while (current) {
        printf("  %s: %s\n", current->name, current->value);
        current = current->next;
    }
}

void html_beautify(struct Tree *tree) {
    if (!tree->root) {
        printf("No nodes to beautify\n");
        return;
    }

    struct Node *current = tree->root;
    struct Node *previous = NULL;

    while (current) {
        if (current->next) {
            previous = current;
            current = current->next;
        } else {
            break;
        }
    }

    if (previous) {
        previous->next = NULL;
    } else {
        tree->root = NULL;
    }

    while (current) {
        printf("  %s: %s\n", current->name, current->value);
        current = current->next;
    }
}

int main() {
    struct Tree *tree = malloc(sizeof(struct Tree));
    insert_node(tree, "a", "apple");
    insert_node(tree, "b", "ball");
    insert_node(tree, "c", "cat");
    insert_node(tree, "d", "dog");

    html_beautify(tree);

    print_tree(tree);

    return 0;
}