//MISTRAL-7B DATASET v1.0 Category: Searching algorithm ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define TREE_HEIGHT 16
#define MAX_ELEMENTS 100000

typedef struct tree_node {
    int key;
    struct tree_node *left, *right;
} tree_node;

void create_tree(tree_node **tree, int *array, int size) {
    *tree = malloc(sizeof(tree_node));
    if (!*tree) {
        printf("Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    if (size <= 0) {
        (*tree)->left = NULL;
        (*tree)->right = NULL;
        return;
    }

    (*tree)->key = array[0];

    create_tree(&((*tree)->left), array + 1, size - 1);
    create_tree(&((*tree)->right), array + size / 2, size - size / 2);
}

int search(tree_node *tree, int key) {
    if (tree == NULL)
        return -1;

    if (tree->key == key)
        return 0;

    if (key < tree->key)
        return search(tree->left, key);

    return search(tree->right, key);
}

void print_tree(tree_node *tree, int space) {
    if (tree == NULL)
        return;

    print_tree(tree->right, space + 5);

    for (int i = 0; i < space; i++)
        putchar(' ');

    putchar(tree->key > 0 ? '+' : '-');
    putchar('-');
    putchar(' ');
    putchar('|');
    putchar(' ');
    putchar('I' + abs(tree->key) % 26);
    putchar(':');
    putchar(' ');
    putchar(tree->key < 0 ? '(' : ' ');
    putchar(abs(tree->key));
    putchar(tree->key < 0 ? ')' : ' ');
    putchar('\n');

    print_tree(tree->left, space);
}

int main() {
    srand(time(NULL));

    int array[MAX_ELEMENTS];

    for (int i = 0; i < MAX_ELEMENTS; i++)
        array[i] = rand() % 100;

    tree_node *tree;
    create_tree(&tree, array, MAX_ELEMENTS);

    int target = rand() % 100;
    int result = search(tree, target);

    if (result == -1)
        printf("Target not found in the tree\n");
    else
        printf("Target found at depth %d\n", -log2(result + 1));

    printf("\nTree representation:\n");
    print_tree(tree, 0);

    free(tree);
    return 0;
}