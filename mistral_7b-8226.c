//MISTRAL-7B DATASET v1.0 Category: Data structures visualization ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LEN 50
#define MAX_STR_LEN 100

typedef struct Node {
    int key;
    char str[MAX_STR_LEN + 1];
    struct Node *left, *right;
} Node;

Node *create_node(int key, const char *str) {
    Node *new_node = (Node *) malloc(sizeof(Node));
    if (!new_node) return NULL;

    new_node->key = key;
    strcpy(new_node->str, str);
    new_node->left = NULL;
    new_node->right = NULL;

    return new_node;
}

void dfs_tree_print(Node *root, int depth) {
    if (!root) return;

    for (int i = 0; i < depth * 2; ++i) putchar(' ');

    printf("%d: %s\n", root->key, root->str);

    dfs_tree_print(root->left, depth + 1);
    dfs_tree_print(root->right, depth + 1);
}

Node *insert(Node *root, int key, const char *str) {
    if (!root) return create_node(key, str);

    if (key < root->key) root->left = insert(root->left, key, str);
    else root->right = insert(root->right, key, str);

    return root;
}

Node *search(Node *root, int key) {
    if (!root || root->key == key) return root;

    if (root->key < key) return search(root->right, key);

    return search(root->left, key);
}

int main() {
    Node *tree = NULL;

    tree = insert(tree, 10, "Apple");
    tree = insert(tree, 5, "Banana");
    tree = insert(tree, 15, "Cherry");
    tree = insert(tree, 3, "Durian");

    dfs_tree_print(tree, 0);

    Node *search_node = search(tree, 5);
    if (search_node) {
        printf("Search found: %s\n", search_node->str);
    } else {
        printf("Search not found.\n");
    }

    return 0;
}